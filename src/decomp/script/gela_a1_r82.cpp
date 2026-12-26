// script / GELA mission section, agent 1 round 82: gela level script functions (one per code shape; the functions of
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

// BroLvl_gela_AllClearLines_Wait_5B9000 (005B9000): a piece of BroLvl_gela_AllClearLines (+0x140); the texts BAN_BLO_HAW_Icouldusea, BAN_HAW_BLO_Watchout, BAN_KEL_BLO_Ineedhelpo, BAN_BLO_Takethatyalousy, BAN_HAW_KEL_Getdown; calls Scr_Wait, ScriptString_FromText, ScriptString_Release; the script interface's 0x922188, 0x92220C, 0x922230; an SEH frame
void BroLvl_gela_AllClearLines_Wait_5B9000(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 005B9000 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005B9006 push 0xFFFFFFFF
    Push(c, 0x34EB14u);  // 005B9008 push 0x34EB14
    Push(c, c.eax);  // 005B900D push eax
    c.eax = R32(0x921EBCu);  // 005B900E mov eax, [0x00921EBC]
    W32(c.fs_base, c.esp);  // 005B9013 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005B901A sub esp, 0x08
    ua = c.eax;
    Push(c, c.esi);  // 005B901F push esi
    if (ua != 0) {  // 005B9020 jz 0x005B9027
        c.eax = c.eax + 0x4u;  // 005B9022 add eax, 0x04
        goto loc_005B9029;  // 005B9025 jmp 0x005B9029
    }
    c.eax = 0u;  // 005B9027 xor eax, eax
loc_005B9029:
    c.eax = R32(c.eax);  // 005B9029 mov eax, [eax]
    Push(c, 0x22E40067u);  // 005B902B push 0x22E40067
    Push(c, c.eax);  // 005B9030 push eax
    CallAt(c, R32(0x922188u), 0x005B9037);  // 005B9031 call [0x00922188]
    Push(c, 0x40400000u);  // 005B9037 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x005B9041);  // 005B903C call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 005B9041 add esp, 0x0C
    Push(c, 0x8088FCu);  // 005B9044 push 0x8088FC
    c.ecx = c.esp + 0x8u;  // 005B9049 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005B9052);  // 005B904D call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005B9052 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x848u);  // 005B9057 mov eax, [eax+0x848]
    Push(c, 0x0u);  // 005B905D push 0x00
    Push(c, 0x0u);  // 005B905F push 0x00
    c.ecx = c.esp + 0xCu;  // 005B9061 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005B9065 push ecx
    Push(c, c.eax);  // 005B9066 push eax
    W32(c.esp + 0x24u, 0x0u);  // 005B9067 mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x92220Cu), 0x005B9075);  // 005B906F call [0x0092220C]
    c.esi = c.esi | 0xFFFFFFFFu;  // 005B9075 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 005B9078 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005B907B lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005B907F mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005B9088);  // 005B9083 call 0x0011D640
    Push(c, 0x3F800000u);  // 005B9088 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x005B9093);  // 005B908D call [0x00922230]
    { uint32_t ea = (uint32_t)(0x808880u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005B9093 fadd [0x00808880]
    FstpF(c, c.esp);  // 005B9099 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005B90A1);  // 005B909C call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005B90A1 add esp, 0x04
    Push(c, 0x808868u);  // 005B90A4 push 0x808868
    c.ecx = c.esp + 0x8u;  // 005B90A9 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005B90B2);  // 005B90AD call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005B90B2 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x864u);  // 005B90B8 mov eax, [edx+0x864]
    Push(c, 0x0u);  // 005B90BE push 0x00
    Push(c, 0x0u);  // 005B90C0 push 0x00
    c.ecx = c.esp + 0xCu;  // 005B90C2 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005B90C6 push ecx
    Push(c, c.eax);  // 005B90C7 push eax
    W32(c.esp + 0x24u, 0x1u);  // 005B90C8 mov dword ptr [esp+0x24], 0x01
    CallAt(c, R32(0x92220Cu), 0x005B90D6);  // 005B90D0 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005B90D6 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005B90D9 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005B90DD mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005B90E6);  // 005B90E1 call 0x0011D640
    Push(c, 0x40000000u);  // 005B90E6 push 0x40000000
    CallAt(c, R32(0x922230u), 0x005B90F1);  // 005B90EB call [0x00922230]
    { uint32_t ea = (uint32_t)(0x805AF8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005B90F1 fadd [0x00805AF8]
    FstpF(c, c.esp);  // 005B90F7 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005B90FF);  // 005B90FA call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005B90FF add esp, 0x04
    Push(c, 0x8088E4u);  // 005B9102 push 0x8088E4
    c.ecx = c.esp + 0x8u;  // 005B9107 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005B9110);  // 005B910B call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005B9110 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x840u);  // 005B9116 mov eax, [edx+0x840]
    Push(c, 0x0u);  // 005B911C push 0x00
    Push(c, 0x0u);  // 005B911E push 0x00
    c.ecx = c.esp + 0xCu;  // 005B9120 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005B9124 push ecx
    Push(c, c.eax);  // 005B9125 push eax
    W32(c.esp + 0x24u, 0x2u);  // 005B9126 mov dword ptr [esp+0x24], 0x02
    CallAt(c, R32(0x92220Cu), 0x005B9134);  // 005B912E call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005B9134 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005B9137 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005B913B mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005B9144);  // 005B913F call 0x0011D640
    Push(c, 0x3F800000u);  // 005B9144 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x005B914F);  // 005B9149 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x808880u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005B914F fadd [0x00808880]
    FstpF(c, c.esp);  // 005B9155 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005B915D);  // 005B9158 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005B915D add esp, 0x04
    Push(c, 0x8088CCu);  // 005B9160 push 0x8088CC
    c.ecx = c.esp + 0x8u;  // 005B9165 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005B916E);  // 005B9169 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005B916E mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x848u);  // 005B9174 mov eax, [edx+0x848]
    Push(c, 0x0u);  // 005B917A push 0x00
    Push(c, 0x0u);  // 005B917C push 0x00
    c.ecx = c.esp + 0xCu;  // 005B917E lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005B9182 push ecx
    Push(c, c.eax);  // 005B9183 push eax
    W32(c.esp + 0x24u, 0x3u);  // 005B9184 mov dword ptr [esp+0x24], 0x03
    CallAt(c, R32(0x92220Cu), 0x005B9192);  // 005B918C call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005B9192 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005B9195 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005B9199 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005B91A2);  // 005B919D call 0x0011D640
    Push(c, 0x40000000u);  // 005B91A2 push 0x40000000
    CallAt(c, R32(0x922230u), 0x005B91AD);  // 005B91A7 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x805AF8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005B91AD fadd [0x00805AF8]
    FstpF(c, c.esp);  // 005B91B3 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005B91BB);  // 005B91B6 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005B91BB add esp, 0x04
    Push(c, 0x8088B8u);  // 005B91BE push 0x8088B8
    c.ecx = c.esp + 0x8u;  // 005B91C3 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005B91CC);  // 005B91C7 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005B91CC mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x840u);  // 005B91D2 mov eax, [edx+0x840]
    Push(c, 0x0u);  // 005B91D8 push 0x00
    Push(c, 0x0u);  // 005B91DA push 0x00
    c.ecx = c.esp + 0xCu;  // 005B91DC lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005B91E0 push ecx
    Push(c, c.eax);  // 005B91E1 push eax
    W32(c.esp + 0x24u, 0x4u);  // 005B91E2 mov dword ptr [esp+0x24], 0x04
    CallAt(c, R32(0x92220Cu), 0x005B91F0);  // 005B91EA call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005B91F0 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005B91F3 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005B91F7 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005B9200);  // 005B91FB call 0x0011D640
    Push(c, 0x3F800000u);  // 005B9200 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x005B920B);  // 005B9205 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x808880u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005B920B fadd [0x00808880]
    FstpF(c, c.esp);  // 005B9211 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005B9219);  // 005B9214 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005B9219 add esp, 0x04
    Push(c, 0x8088CCu);  // 005B921C push 0x8088CC
    c.ecx = c.esp + 0x8u;  // 005B9221 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005B922A);  // 005B9225 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005B922A mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x848u);  // 005B9230 mov eax, [edx+0x848]
    Push(c, 0x0u);  // 005B9236 push 0x00
    Push(c, 0x0u);  // 005B9238 push 0x00
    c.ecx = c.esp + 0xCu;  // 005B923A lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005B923E push ecx
    Push(c, c.eax);  // 005B923F push eax
    W32(c.esp + 0x24u, 0x5u);  // 005B9240 mov dword ptr [esp+0x24], 0x05
    CallAt(c, R32(0x92220Cu), 0x005B924E);  // 005B9248 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005B924E add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005B9251 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005B9255 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005B925E);  // 005B9259 call 0x0011D640
    Push(c, 0x40000000u);  // 005B925E push 0x40000000
    CallAt(c, R32(0x922230u), 0x005B9269);  // 005B9263 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x805AF8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005B9269 fadd [0x00805AF8]
    FstpF(c, c.esp);  // 005B926F fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005B9277);  // 005B9272 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005B9277 add esp, 0x04
    Push(c, 0x8088B8u);  // 005B927A push 0x8088B8
    c.ecx = c.esp + 0x8u;  // 005B927F lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005B9288);  // 005B9283 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005B9288 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x840u);  // 005B928E mov eax, [edx+0x840]
    Push(c, 0x0u);  // 005B9294 push 0x00
    W32(c.esp + 0x18u, 0x6u);  // 005B9296 mov dword ptr [esp+0x18], 0x06
    Push(c, 0x0u);  // 005B929E push 0x00
    c.ecx = c.esp + 0xCu;  // 005B92A0 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005B92A4 push ecx
    Push(c, c.eax);  // 005B92A5 push eax
    CallAt(c, R32(0x92220Cu), 0x005B92AC);  // 005B92A6 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005B92AC add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005B92AF lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005B92B3 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005B92BC);  // 005B92B7 call 0x0011D640
    Push(c, 0x8088FCu);  // 005B92BC push 0x8088FC
    c.ecx = c.esp + 0x8u;  // 005B92C1 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005B92CA);  // 005B92C5 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005B92CA mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x848u);  // 005B92D0 mov eax, [edx+0x848]
    Push(c, 0x0u);  // 005B92D6 push 0x00
    Push(c, 0x0u);  // 005B92D8 push 0x00
    c.ecx = c.esp + 0xCu;  // 005B92DA lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005B92DE push ecx
    Push(c, c.eax);  // 005B92DF push eax
    W32(c.esp + 0x24u, 0x7u);  // 005B92E0 mov dword ptr [esp+0x24], 0x07
    CallAt(c, R32(0x92220Cu), 0x005B92EE);  // 005B92E8 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005B92EE add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005B92F1 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005B92F5 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005B92FE);  // 005B92F9 call 0x0011D640
    Push(c, 0x3F800000u);  // 005B92FE push 0x3F800000
    CallAt(c, R32(0x922230u), 0x005B9309);  // 005B9303 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x808880u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005B9309 fadd [0x00808880]
    FstpF(c, c.esp);  // 005B930F fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005B9317);  // 005B9312 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005B9317 add esp, 0x04
    Push(c, 0x808868u);  // 005B931A push 0x808868
    c.ecx = c.esp + 0x8u;  // 005B931F lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005B9328);  // 005B9323 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005B9328 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x864u);  // 005B932E mov eax, [edx+0x864]
    Push(c, 0x0u);  // 005B9334 push 0x00
    Push(c, 0x0u);  // 005B9336 push 0x00
    c.ecx = c.esp + 0xCu;  // 005B9338 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005B933C push ecx
    Push(c, c.eax);  // 005B933D push eax
    W32(c.esp + 0x24u, 0x8u);  // 005B933E mov dword ptr [esp+0x24], 0x08
    CallAt(c, R32(0x92220Cu), 0x005B934C);  // 005B9346 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005B934C add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005B934F lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005B9353 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005B935C);  // 005B9357 call 0x0011D640
    Push(c, 0x40000000u);  // 005B935C push 0x40000000
    CallAt(c, R32(0x922230u), 0x005B9367);  // 005B9361 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x805AF8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005B9367 fadd [0x00805AF8]
    FstpF(c, c.esp);  // 005B936D fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005B9375);  // 005B9370 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005B9375 add esp, 0x04
    Push(c, 0x8088E4u);  // 005B9378 push 0x8088E4
    c.ecx = c.esp + 0x8u;  // 005B937D lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005B9386);  // 005B9381 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005B9386 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x840u);  // 005B938C mov eax, [edx+0x840]
    Push(c, 0x0u);  // 005B9392 push 0x00
    Push(c, 0x0u);  // 005B9394 push 0x00
    c.ecx = c.esp + 0xCu;  // 005B9396 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005B939A push ecx
    Push(c, c.eax);  // 005B939B push eax
    W32(c.esp + 0x24u, 0x9u);  // 005B939C mov dword ptr [esp+0x24], 0x09
    CallAt(c, R32(0x92220Cu), 0x005B93AA);  // 005B93A4 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005B93AA add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005B93AD lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005B93B1 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005B93BA);  // 005B93B5 call 0x0011D640
    Push(c, 0x3F800000u);  // 005B93BA push 0x3F800000
    CallAt(c, R32(0x922230u), 0x005B93C5);  // 005B93BF call [0x00922230]
    { uint32_t ea = (uint32_t)(0x808880u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005B93C5 fadd [0x00808880]
    FstpF(c, c.esp);  // 005B93CB fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005B93D3);  // 005B93CE call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005B93D3 add esp, 0x04
    Push(c, 0x8088CCu);  // 005B93D6 push 0x8088CC
    c.ecx = c.esp + 0x8u;  // 005B93DB lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005B93E4);  // 005B93DF call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005B93E4 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x848u);  // 005B93EA mov eax, [edx+0x848]
    Push(c, 0x0u);  // 005B93F0 push 0x00
    Push(c, 0x0u);  // 005B93F2 push 0x00
    c.ecx = c.esp + 0xCu;  // 005B93F4 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005B93F8 push ecx
    Push(c, c.eax);  // 005B93F9 push eax
    W32(c.esp + 0x24u, 0xAu);  // 005B93FA mov dword ptr [esp+0x24], 0x0A
    CallAt(c, R32(0x92220Cu), 0x005B9408);  // 005B9402 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005B9408 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005B940B lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005B940F mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005B9418);  // 005B9413 call 0x0011D640
    Push(c, 0x40000000u);  // 005B9418 push 0x40000000
    CallAt(c, R32(0x922230u), 0x005B9423);  // 005B941D call [0x00922230]
    { uint32_t ea = (uint32_t)(0x805AF8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005B9423 fadd [0x00805AF8]
    FstpF(c, c.esp);  // 005B9429 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005B9431);  // 005B942C call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005B9431 add esp, 0x04
    Push(c, 0x8088B8u);  // 005B9434 push 0x8088B8
    c.ecx = c.esp + 0x8u;  // 005B9439 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005B9442);  // 005B943D call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005B9442 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x840u);  // 005B9448 mov eax, [edx+0x840]
    Push(c, 0x0u);  // 005B944E push 0x00
    Push(c, 0x0u);  // 005B9450 push 0x00
    c.ecx = c.esp + 0xCu;  // 005B9452 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005B9456 push ecx
    Push(c, c.eax);  // 005B9457 push eax
    W32(c.esp + 0x24u, 0xBu);  // 005B9458 mov dword ptr [esp+0x24], 0x0B
    CallAt(c, R32(0x92220Cu), 0x005B9466);  // 005B9460 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005B9466 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005B9469 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005B946D mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005B9476);  // 005B9471 call 0x0011D640
    Push(c, 0x8088FCu);  // 005B9476 push 0x8088FC
    c.ecx = c.esp + 0x8u;  // 005B947B lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005B9484);  // 005B947F call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005B9484 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x848u);  // 005B948A mov eax, [edx+0x848]
    Push(c, 0x0u);  // 005B9490 push 0x00
    Push(c, 0x0u);  // 005B9492 push 0x00
    c.ecx = c.esp + 0xCu;  // 005B9494 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005B9498 push ecx
    Push(c, c.eax);  // 005B9499 push eax
    W32(c.esp + 0x24u, 0xCu);  // 005B949A mov dword ptr [esp+0x24], 0x0C
    CallAt(c, R32(0x92220Cu), 0x005B94A8);  // 005B94A2 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005B94A8 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005B94AB lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005B94AF mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005B94B8);  // 005B94B3 call 0x0011D640
    Push(c, 0x3F800000u);  // 005B94B8 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x005B94C3);  // 005B94BD call [0x00922230]
    { uint32_t ea = (uint32_t)(0x808880u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005B94C3 fadd [0x00808880]
    FstpF(c, c.esp);  // 005B94C9 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005B94D1);  // 005B94CC call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005B94D1 add esp, 0x04
    Push(c, 0x808868u);  // 005B94D4 push 0x808868
    c.ecx = c.esp + 0x8u;  // 005B94D9 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005B94E2);  // 005B94DD call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005B94E2 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x864u);  // 005B94E8 mov eax, [edx+0x864]
    Push(c, 0x0u);  // 005B94EE push 0x00
    Push(c, 0x0u);  // 005B94F0 push 0x00
    c.ecx = c.esp + 0xCu;  // 005B94F2 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005B94F6 push ecx
    Push(c, c.eax);  // 005B94F7 push eax
    W32(c.esp + 0x24u, 0xDu);  // 005B94F8 mov dword ptr [esp+0x24], 0x0D
    CallAt(c, R32(0x92220Cu), 0x005B9506);  // 005B9500 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005B9506 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005B9509 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005B950D mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005B9516);  // 005B9511 call 0x0011D640
    Push(c, 0x40000000u);  // 005B9516 push 0x40000000
    CallAt(c, R32(0x922230u), 0x005B9521);  // 005B951B call [0x00922230]
    { uint32_t ea = (uint32_t)(0x805AF8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005B9521 fadd [0x00805AF8]
    FstpF(c, c.esp);  // 005B9527 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005B952F);  // 005B952A call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005B952F add esp, 0x04
    Push(c, 0x8088E4u);  // 005B9532 push 0x8088E4
    c.ecx = c.esp + 0x8u;  // 005B9537 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005B9540);  // 005B953B call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005B9540 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x840u);  // 005B9546 mov eax, [edx+0x840]
    Push(c, 0x0u);  // 005B954C push 0x00
    Push(c, 0x0u);  // 005B954E push 0x00
    c.ecx = c.esp + 0xCu;  // 005B9550 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005B9554 push ecx
    Push(c, c.eax);  // 005B9555 push eax
    W32(c.esp + 0x24u, 0xEu);  // 005B9556 mov dword ptr [esp+0x24], 0x0E
    CallAt(c, R32(0x92220Cu), 0x005B9564);  // 005B955E call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005B9564 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005B9567 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005B956B mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005B9574);  // 005B956F call 0x0011D640
    Push(c, 0x3F800000u);  // 005B9574 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x005B957F);  // 005B9579 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x808880u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005B957F fadd [0x00808880]
    FstpF(c, c.esp);  // 005B9585 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005B958D);  // 005B9588 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005B958D add esp, 0x04
    Push(c, 0x8088CCu);  // 005B9590 push 0x8088CC
    c.ecx = c.esp + 0x8u;  // 005B9595 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005B959E);  // 005B9599 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005B959E mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x848u);  // 005B95A4 mov eax, [edx+0x848]
    Push(c, 0x0u);  // 005B95AA push 0x00
    Push(c, 0x0u);  // 005B95AC push 0x00
    c.ecx = c.esp + 0xCu;  // 005B95AE lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005B95B2 push ecx
    Push(c, c.eax);  // 005B95B3 push eax
    W32(c.esp + 0x24u, 0xFu);  // 005B95B4 mov dword ptr [esp+0x24], 0x0F
    CallAt(c, R32(0x92220Cu), 0x005B95C2);  // 005B95BC call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005B95C2 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005B95C5 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005B95C9 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005B95D2);  // 005B95CD call 0x0011D640
    Push(c, 0x40000000u);  // 005B95D2 push 0x40000000
    CallAt(c, R32(0x922230u), 0x005B95DD);  // 005B95D7 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x805AF8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005B95DD fadd [0x00805AF8]
    FstpF(c, c.esp);  // 005B95E3 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005B95EB);  // 005B95E6 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005B95EB add esp, 0x04
    Push(c, 0x8088B8u);  // 005B95EE push 0x8088B8
    c.ecx = c.esp + 0xCu;  // 005B95F3 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005B95FC);  // 005B95F7 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005B95FC mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x840u);  // 005B9602 mov eax, [edx+0x840]
    Push(c, 0x0u);  // 005B9608 push 0x00
    Push(c, 0x0u);  // 005B960A push 0x00
    c.ecx = c.esp + 0x10u;  // 005B960C lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005B9610 push ecx
    Push(c, c.eax);  // 005B9611 push eax
    W32(c.esp + 0x24u, 0x10u);  // 005B9612 mov dword ptr [esp+0x24], 0x10
    CallAt(c, R32(0x92220Cu), 0x005B9620);  // 005B961A call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005B9620 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 005B9623 lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, c.esi);  // 005B9627 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005B9630);  // 005B962B call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 005B9630 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 005B9634 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005B963B pop esi
    c.esp = c.esp + 0x14u;  // 005B963C add esp, 0x14
    return Ret(c);  // 005B963F ret
}

// BroLvl_gela_Wait_5B96F0 (005B96F0): a piece of FUN_005b9640 (+0xB0); the texts SQD_BLO_TAC_02_ActionRigh, SQD_HAW_INA_01_FindCover, SQD_KEL_ENE_01_EnemyAhead, BAN_BLO_Takethatyalousy, BAN_HAW_KEL_Getdown, SQD_HAW_SPD_04_HeadsDown, BAN_BLO_HAW_Icouldusea, SQD_HAW_SIT_06_Machinegun, BAN_KEL_BLO_Ineedhelpo, SQD_HAW_SIT_14_SecondFloo, BAN_BLO_KEL_Lookout, SQD_KEL_INA_01_FindCover; calls Scr_Wait, ScriptString_FromText, ScriptString_Release; the script interface's 0x922188, 0x92220C, 0x922230; an SEH frame
void BroLvl_gela_Wait_5B96F0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 005B96F0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005B96F6 push 0xFFFFFFFF
    Push(c, 0x34EBB8u);  // 005B96F8 push 0x34EBB8
    Push(c, c.eax);  // 005B96FD push eax
    c.eax = R32(0x921EBCu);  // 005B96FE mov eax, [0x00921EBC]
    W32(c.fs_base, c.esp);  // 005B9703 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005B970A sub esp, 0x08
    ua = c.eax;
    Push(c, c.esi);  // 005B970F push esi
    if (ua != 0) {  // 005B9710 jz 0x005B9717
        c.eax = c.eax + 0x4u;  // 005B9712 add eax, 0x04
        goto loc_005B9719;  // 005B9715 jmp 0x005B9719
    }
    c.eax = 0u;  // 005B9717 xor eax, eax
loc_005B9719:
    c.eax = R32(c.eax);  // 005B9719 mov eax, [eax]
    Push(c, 0x24E40067u);  // 005B971B push 0x24E40067
    Push(c, c.eax);  // 005B9720 push eax
    CallAt(c, R32(0x922188u), 0x005B9727);  // 005B9721 call [0x00922188]
    Push(c, 0x40A00000u);  // 005B9727 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x005B9731);  // 005B972C call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 005B9731 add esp, 0x0C
    Push(c, 0x8089E8u);  // 005B9734 push 0x8089E8
    c.ecx = c.esp + 0x8u;  // 005B9739 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005B9742);  // 005B973D call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005B9742 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x848u);  // 005B9747 mov eax, [eax+0x848]
    Push(c, 0x0u);  // 005B974D push 0x00
    Push(c, 0x0u);  // 005B974F push 0x00
    c.ecx = c.esp + 0xCu;  // 005B9751 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005B9755 push ecx
    Push(c, c.eax);  // 005B9756 push eax
    W32(c.esp + 0x24u, 0x0u);  // 005B9757 mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x92220Cu), 0x005B9765);  // 005B975F call [0x0092220C]
    c.esi = c.esi | 0xFFFFFFFFu;  // 005B9765 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 005B9768 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005B976B lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005B976F mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005B9778);  // 005B9773 call 0x0011D640
    Push(c, 0x3F800000u);  // 005B9778 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x005B9783);  // 005B977D call [0x00922230]
    { uint32_t ea = (uint32_t)(0x808880u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005B9783 fadd [0x00808880]
    FstpF(c, c.esp);  // 005B9789 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005B9791);  // 005B978C call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005B9791 add esp, 0x04
    Push(c, 0x8089CCu);  // 005B9794 push 0x8089CC
    c.ecx = c.esp + 0x8u;  // 005B9799 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005B97A2);  // 005B979D call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005B97A2 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x864u);  // 005B97A8 mov eax, [edx+0x864]
    Push(c, 0x0u);  // 005B97AE push 0x00
    Push(c, 0x0u);  // 005B97B0 push 0x00
    c.ecx = c.esp + 0xCu;  // 005B97B2 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005B97B6 push ecx
    Push(c, c.eax);  // 005B97B7 push eax
    W32(c.esp + 0x24u, 0x1u);  // 005B97B8 mov dword ptr [esp+0x24], 0x01
    CallAt(c, R32(0x92220Cu), 0x005B97C6);  // 005B97C0 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005B97C6 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005B97C9 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005B97CD mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005B97D6);  // 005B97D1 call 0x0011D640
    Push(c, 0x40000000u);  // 005B97D6 push 0x40000000
    CallAt(c, R32(0x922230u), 0x005B97E1);  // 005B97DB call [0x00922230]
    { uint32_t ea = (uint32_t)(0x805AF8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005B97E1 fadd [0x00805AF8]
    FstpF(c, c.esp);  // 005B97E7 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005B97EF);  // 005B97EA call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005B97EF add esp, 0x04
    Push(c, 0x8089B0u);  // 005B97F2 push 0x8089B0
    c.ecx = c.esp + 0x8u;  // 005B97F7 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005B9800);  // 005B97FB call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005B9800 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x840u);  // 005B9806 mov eax, [edx+0x840]
    Push(c, 0x0u);  // 005B980C push 0x00
    Push(c, 0x0u);  // 005B980E push 0x00
    c.ecx = c.esp + 0xCu;  // 005B9810 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005B9814 push ecx
    Push(c, c.eax);  // 005B9815 push eax
    W32(c.esp + 0x24u, 0x2u);  // 005B9816 mov dword ptr [esp+0x24], 0x02
    CallAt(c, R32(0x92220Cu), 0x005B9824);  // 005B981E call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005B9824 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005B9827 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005B982B mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005B9834);  // 005B982F call 0x0011D640
    Push(c, 0x3F800000u);  // 005B9834 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x005B983F);  // 005B9839 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x808880u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005B983F fadd [0x00808880]
    FstpF(c, c.esp);  // 005B9845 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005B984D);  // 005B9848 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005B984D add esp, 0x04
    Push(c, 0x8088CCu);  // 005B9850 push 0x8088CC
    c.ecx = c.esp + 0x8u;  // 005B9855 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005B985E);  // 005B9859 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005B985E mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x848u);  // 005B9864 mov eax, [edx+0x848]
    Push(c, 0x0u);  // 005B986A push 0x00
    Push(c, 0x0u);  // 005B986C push 0x00
    c.ecx = c.esp + 0xCu;  // 005B986E lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005B9872 push ecx
    Push(c, c.eax);  // 005B9873 push eax
    W32(c.esp + 0x24u, 0x3u);  // 005B9874 mov dword ptr [esp+0x24], 0x03
    CallAt(c, R32(0x92220Cu), 0x005B9882);  // 005B987C call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005B9882 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005B9885 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005B9889 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005B9892);  // 005B988D call 0x0011D640
    Push(c, 0x40000000u);  // 005B9892 push 0x40000000
    CallAt(c, R32(0x922230u), 0x005B989D);  // 005B9897 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x805AF8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005B989D fadd [0x00805AF8]
    FstpF(c, c.esp);  // 005B98A3 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005B98AB);  // 005B98A6 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005B98AB add esp, 0x04
    Push(c, 0x8088B8u);  // 005B98AE push 0x8088B8
    c.ecx = c.esp + 0x8u;  // 005B98B3 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005B98BC);  // 005B98B7 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005B98BC mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x840u);  // 005B98C2 mov eax, [edx+0x840]
    Push(c, 0x0u);  // 005B98C8 push 0x00
    Push(c, 0x0u);  // 005B98CA push 0x00
    c.ecx = c.esp + 0xCu;  // 005B98CC lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005B98D0 push ecx
    Push(c, c.eax);  // 005B98D1 push eax
    W32(c.esp + 0x24u, 0x4u);  // 005B98D2 mov dword ptr [esp+0x24], 0x04
    CallAt(c, R32(0x92220Cu), 0x005B98E0);  // 005B98DA call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005B98E0 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005B98E3 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005B98E7 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005B98F0);  // 005B98EB call 0x0011D640
    Push(c, 0x3F800000u);  // 005B98F0 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x005B98FB);  // 005B98F5 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x808880u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005B98FB fadd [0x00808880]
    FstpF(c, c.esp);  // 005B9901 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005B9909);  // 005B9904 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005B9909 add esp, 0x04
    Push(c, 0x808994u);  // 005B990C push 0x808994
    c.ecx = c.esp + 0x8u;  // 005B9911 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005B991A);  // 005B9915 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005B991A mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x864u);  // 005B9920 mov eax, [edx+0x864]
    Push(c, 0x0u);  // 005B9926 push 0x00
    Push(c, 0x0u);  // 005B9928 push 0x00
    c.ecx = c.esp + 0xCu;  // 005B992A lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005B992E push ecx
    Push(c, c.eax);  // 005B992F push eax
    W32(c.esp + 0x24u, 0x5u);  // 005B9930 mov dword ptr [esp+0x24], 0x05
    CallAt(c, R32(0x92220Cu), 0x005B993E);  // 005B9938 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005B993E add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005B9941 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005B9945 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005B994E);  // 005B9949 call 0x0011D640
    Push(c, 0x40000000u);  // 005B994E push 0x40000000
    CallAt(c, R32(0x922230u), 0x005B9959);  // 005B9953 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x805AF8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005B9959 fadd [0x00805AF8]
    FstpF(c, c.esp);  // 005B995F fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005B9967);  // 005B9962 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005B9967 add esp, 0x04
    Push(c, 0x8088B8u);  // 005B996A push 0x8088B8
    c.ecx = c.esp + 0x8u;  // 005B996F lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005B9978);  // 005B9973 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005B9978 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x840u);  // 005B997E mov eax, [edx+0x840]
    Push(c, 0x0u);  // 005B9984 push 0x00
    W32(c.esp + 0x18u, 0x6u);  // 005B9986 mov dword ptr [esp+0x18], 0x06
    Push(c, 0x0u);  // 005B998E push 0x00
    c.ecx = c.esp + 0xCu;  // 005B9990 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005B9994 push ecx
    Push(c, c.eax);  // 005B9995 push eax
    CallAt(c, R32(0x92220Cu), 0x005B999C);  // 005B9996 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005B999C add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005B999F lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005B99A3 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005B99AC);  // 005B99A7 call 0x0011D640
    Push(c, 0x40000000u);  // 005B99AC push 0x40000000
    CallAt(c, R32(0x922230u), 0x005B99B7);  // 005B99B1 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x805AF8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005B99B7 fadd [0x00805AF8]
    FstpF(c, c.esp);  // 005B99BD fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005B99C5);  // 005B99C0 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005B99C5 add esp, 0x04
    Push(c, 0x8088FCu);  // 005B99C8 push 0x8088FC
    c.ecx = c.esp + 0x8u;  // 005B99CD lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005B99D6);  // 005B99D1 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005B99D6 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x848u);  // 005B99DC mov eax, [edx+0x848]
    Push(c, 0x0u);  // 005B99E2 push 0x00
    Push(c, 0x0u);  // 005B99E4 push 0x00
    c.ecx = c.esp + 0xCu;  // 005B99E6 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005B99EA push ecx
    Push(c, c.eax);  // 005B99EB push eax
    W32(c.esp + 0x24u, 0x7u);  // 005B99EC mov dword ptr [esp+0x24], 0x07
    CallAt(c, R32(0x92220Cu), 0x005B99FA);  // 005B99F4 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005B99FA add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005B99FD lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005B9A01 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005B9A0A);  // 005B9A05 call 0x0011D640
    Push(c, 0x3F800000u);  // 005B9A0A push 0x3F800000
    CallAt(c, R32(0x922230u), 0x005B9A15);  // 005B9A0F call [0x00922230]
    { uint32_t ea = (uint32_t)(0x808880u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005B9A15 fadd [0x00808880]
    FstpF(c, c.esp);  // 005B9A1B fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005B9A23);  // 005B9A1E call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005B9A23 add esp, 0x04
    Push(c, 0x808978u);  // 005B9A26 push 0x808978
    c.ecx = c.esp + 0x8u;  // 005B9A2B lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005B9A34);  // 005B9A2F call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005B9A34 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x864u);  // 005B9A3A mov eax, [edx+0x864]
    Push(c, 0x0u);  // 005B9A40 push 0x00
    Push(c, 0x0u);  // 005B9A42 push 0x00
    c.ecx = c.esp + 0xCu;  // 005B9A44 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005B9A48 push ecx
    Push(c, c.eax);  // 005B9A49 push eax
    W32(c.esp + 0x24u, 0x8u);  // 005B9A4A mov dword ptr [esp+0x24], 0x08
    CallAt(c, R32(0x92220Cu), 0x005B9A58);  // 005B9A52 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005B9A58 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005B9A5B lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005B9A5F mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005B9A68);  // 005B9A63 call 0x0011D640
    Push(c, 0x40000000u);  // 005B9A68 push 0x40000000
    CallAt(c, R32(0x922230u), 0x005B9A73);  // 005B9A6D call [0x00922230]
    { uint32_t ea = (uint32_t)(0x805AF8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005B9A73 fadd [0x00805AF8]
    FstpF(c, c.esp);  // 005B9A79 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005B9A81);  // 005B9A7C call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005B9A81 add esp, 0x04
    Push(c, 0x8088E4u);  // 005B9A84 push 0x8088E4
    c.ecx = c.esp + 0x8u;  // 005B9A89 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005B9A92);  // 005B9A8D call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005B9A92 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x840u);  // 005B9A98 mov eax, [edx+0x840]
    Push(c, 0x0u);  // 005B9A9E push 0x00
    Push(c, 0x0u);  // 005B9AA0 push 0x00
    c.ecx = c.esp + 0xCu;  // 005B9AA2 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005B9AA6 push ecx
    Push(c, c.eax);  // 005B9AA7 push eax
    W32(c.esp + 0x24u, 0x9u);  // 005B9AA8 mov dword ptr [esp+0x24], 0x09
    CallAt(c, R32(0x92220Cu), 0x005B9AB6);  // 005B9AB0 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005B9AB6 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005B9AB9 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005B9ABD mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005B9AC6);  // 005B9AC1 call 0x0011D640
    Push(c, 0x3F800000u);  // 005B9AC6 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x005B9AD1);  // 005B9ACB call [0x00922230]
    { uint32_t ea = (uint32_t)(0x808880u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005B9AD1 fadd [0x00808880]
    FstpF(c, c.esp);  // 005B9AD7 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005B9ADF);  // 005B9ADA call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005B9ADF add esp, 0x04
    Push(c, 0x8088CCu);  // 005B9AE2 push 0x8088CC
    c.ecx = c.esp + 0x8u;  // 005B9AE7 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005B9AF0);  // 005B9AEB call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005B9AF0 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x848u);  // 005B9AF6 mov eax, [edx+0x848]
    Push(c, 0x0u);  // 005B9AFC push 0x00
    Push(c, 0x0u);  // 005B9AFE push 0x00
    c.ecx = c.esp + 0xCu;  // 005B9B00 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005B9B04 push ecx
    Push(c, c.eax);  // 005B9B05 push eax
    W32(c.esp + 0x24u, 0xAu);  // 005B9B06 mov dword ptr [esp+0x24], 0x0A
    CallAt(c, R32(0x92220Cu), 0x005B9B14);  // 005B9B0E call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005B9B14 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005B9B17 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005B9B1B mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005B9B24);  // 005B9B1F call 0x0011D640
    Push(c, 0x40000000u);  // 005B9B24 push 0x40000000
    CallAt(c, R32(0x922230u), 0x005B9B2F);  // 005B9B29 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x805AF8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005B9B2F fadd [0x00805AF8]
    FstpF(c, c.esp);  // 005B9B35 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005B9B3D);  // 005B9B38 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005B9B3D add esp, 0x04
    Push(c, 0x8088B8u);  // 005B9B40 push 0x8088B8
    c.ecx = c.esp + 0x8u;  // 005B9B45 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005B9B4E);  // 005B9B49 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005B9B4E mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x840u);  // 005B9B54 mov eax, [edx+0x840]
    Push(c, 0x0u);  // 005B9B5A push 0x00
    Push(c, 0x0u);  // 005B9B5C push 0x00
    c.ecx = c.esp + 0xCu;  // 005B9B5E lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005B9B62 push ecx
    Push(c, c.eax);  // 005B9B63 push eax
    W32(c.esp + 0x24u, 0xBu);  // 005B9B64 mov dword ptr [esp+0x24], 0x0B
    CallAt(c, R32(0x92220Cu), 0x005B9B72);  // 005B9B6C call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005B9B72 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005B9B75 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005B9B79 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005B9B82);  // 005B9B7D call 0x0011D640
    Push(c, 0x40000000u);  // 005B9B82 push 0x40000000
    CallAt(c, R32(0x922230u), 0x005B9B8D);  // 005B9B87 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x805AF8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005B9B8D fadd [0x00805AF8]
    FstpF(c, c.esp);  // 005B9B93 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005B9B9B);  // 005B9B96 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005B9B9B add esp, 0x04
    Push(c, 0x8088FCu);  // 005B9B9E push 0x8088FC
    c.ecx = c.esp + 0x8u;  // 005B9BA3 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005B9BAC);  // 005B9BA7 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005B9BAC mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x848u);  // 005B9BB2 mov eax, [edx+0x848]
    Push(c, 0x0u);  // 005B9BB8 push 0x00
    Push(c, 0x0u);  // 005B9BBA push 0x00
    c.ecx = c.esp + 0xCu;  // 005B9BBC lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005B9BC0 push ecx
    Push(c, c.eax);  // 005B9BC1 push eax
    W32(c.esp + 0x24u, 0xCu);  // 005B9BC2 mov dword ptr [esp+0x24], 0x0C
    CallAt(c, R32(0x92220Cu), 0x005B9BD0);  // 005B9BCA call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005B9BD0 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005B9BD3 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005B9BD7 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005B9BE0);  // 005B9BDB call 0x0011D640
    Push(c, 0x3F800000u);  // 005B9BE0 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x005B9BEB);  // 005B9BE5 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x808880u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005B9BEB fadd [0x00808880]
    FstpF(c, c.esp);  // 005B9BF1 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005B9BF9);  // 005B9BF4 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005B9BF9 add esp, 0x04
    Push(c, 0x80895Cu);  // 005B9BFC push 0x80895C
    c.ecx = c.esp + 0x8u;  // 005B9C01 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005B9C0A);  // 005B9C05 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005B9C0A mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x864u);  // 005B9C10 mov eax, [edx+0x864]
    Push(c, 0x0u);  // 005B9C16 push 0x00
    Push(c, 0x0u);  // 005B9C18 push 0x00
    c.ecx = c.esp + 0xCu;  // 005B9C1A lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005B9C1E push ecx
    Push(c, c.eax);  // 005B9C1F push eax
    W32(c.esp + 0x24u, 0xDu);  // 005B9C20 mov dword ptr [esp+0x24], 0x0D
    CallAt(c, R32(0x92220Cu), 0x005B9C2E);  // 005B9C28 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005B9C2E add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005B9C31 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005B9C35 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005B9C3E);  // 005B9C39 call 0x0011D640
    Push(c, 0x40000000u);  // 005B9C3E push 0x40000000
    CallAt(c, R32(0x922230u), 0x005B9C49);  // 005B9C43 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x805AF8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005B9C49 fadd [0x00805AF8]
    FstpF(c, c.esp);  // 005B9C4F fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005B9C57);  // 005B9C52 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005B9C57 add esp, 0x04
    Push(c, 0x808948u);  // 005B9C5A push 0x808948
    c.ecx = c.esp + 0x8u;  // 005B9C5F lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005B9C68);  // 005B9C63 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005B9C68 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x840u);  // 005B9C6E mov eax, [edx+0x840]
    Push(c, 0x0u);  // 005B9C74 push 0x00
    Push(c, 0x0u);  // 005B9C76 push 0x00
    c.ecx = c.esp + 0xCu;  // 005B9C78 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005B9C7C push ecx
    Push(c, c.eax);  // 005B9C7D push eax
    W32(c.esp + 0x24u, 0xEu);  // 005B9C7E mov dword ptr [esp+0x24], 0x0E
    CallAt(c, R32(0x92220Cu), 0x005B9C8C);  // 005B9C86 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005B9C8C add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005B9C8F lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005B9C93 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005B9C9C);  // 005B9C97 call 0x0011D640
    Push(c, 0x3F800000u);  // 005B9C9C push 0x3F800000
    CallAt(c, R32(0x922230u), 0x005B9CA7);  // 005B9CA1 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x808880u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005B9CA7 fadd [0x00808880]
    FstpF(c, c.esp);  // 005B9CAD fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005B9CB5);  // 005B9CB0 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005B9CB5 add esp, 0x04
    Push(c, 0x8088CCu);  // 005B9CB8 push 0x8088CC
    c.ecx = c.esp + 0x8u;  // 005B9CBD lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005B9CC6);  // 005B9CC1 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005B9CC6 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x848u);  // 005B9CCC mov eax, [edx+0x848]
    Push(c, 0x0u);  // 005B9CD2 push 0x00
    Push(c, 0x0u);  // 005B9CD4 push 0x00
    c.ecx = c.esp + 0xCu;  // 005B9CD6 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005B9CDA push ecx
    Push(c, c.eax);  // 005B9CDB push eax
    W32(c.esp + 0x24u, 0xFu);  // 005B9CDC mov dword ptr [esp+0x24], 0x0F
    CallAt(c, R32(0x92220Cu), 0x005B9CEA);  // 005B9CE4 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005B9CEA add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005B9CED lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005B9CF1 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005B9CFA);  // 005B9CF5 call 0x0011D640
    Push(c, 0x40000000u);  // 005B9CFA push 0x40000000
    CallAt(c, R32(0x922230u), 0x005B9D05);  // 005B9CFF call [0x00922230]
    { uint32_t ea = (uint32_t)(0x805AF8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005B9D05 fadd [0x00805AF8]
    FstpF(c, c.esp);  // 005B9D0B fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005B9D13);  // 005B9D0E call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005B9D13 add esp, 0x04
    Push(c, 0x80892Cu);  // 005B9D16 push 0x80892C
    c.ecx = c.esp + 0xCu;  // 005B9D1B lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005B9D24);  // 005B9D1F call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005B9D24 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x840u);  // 005B9D2A mov eax, [edx+0x840]
    Push(c, 0x0u);  // 005B9D30 push 0x00
    Push(c, 0x0u);  // 005B9D32 push 0x00
    c.ecx = c.esp + 0x10u;  // 005B9D34 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005B9D38 push ecx
    Push(c, c.eax);  // 005B9D39 push eax
    W32(c.esp + 0x24u, 0x10u);  // 005B9D3A mov dword ptr [esp+0x24], 0x10
    CallAt(c, R32(0x92220Cu), 0x005B9D48);  // 005B9D42 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005B9D48 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 005B9D4B lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, c.esi);  // 005B9D4F mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005B9D58);  // 005B9D53 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 005B9D58 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 005B9D5C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005B9D63 pop esi
    c.esp = c.esp + 0x14u;  // 005B9D64 add esp, 0x14
    return Ret(c);  // 005B9D67 ret
}

// BroLvl_gela_Wait_5B9E90 (005B9E90): a piece of FUN_005b9d70 (+0x120); the texts BAN_HAW_Firethatriflepr, BAN_KEL_BLO_Keepyourhe, BAN_BLO_KEL_Onyourrigh , BAN_HAW_KEL_Getdown, BAN_BLO_HAW_Icouldusea, BAN_HAW_BLO_Watchout, BAN_KEL_BLO_Ineedhelpo, BAN_BLO_Takethatyalousy, SQD_BLO_TAC_13_TheyreFlan, SQD_KEL_SUP_08_PourItOn; calls Scr_Wait, ScriptString_FromText, ScriptString_Release; the script interface's 0x922188, 0x92220C, 0x922230; an SEH frame
void BroLvl_gela_Wait_5B9E90(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 005B9E90 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005B9E96 push 0xFFFFFFFF
    Push(c, 0x34EC44u);  // 005B9E98 push 0x34EC44
    Push(c, c.eax);  // 005B9E9D push eax
    c.eax = R32(0x921EBCu);  // 005B9E9E mov eax, [0x00921EBC]
    W32(c.fs_base, c.esp);  // 005B9EA3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005B9EAA sub esp, 0x08
    ua = c.eax;
    Push(c, c.esi);  // 005B9EAF push esi
    if (ua != 0) {  // 005B9EB0 jz 0x005B9EB7
        c.eax = c.eax + 0x4u;  // 005B9EB2 add eax, 0x04
        goto loc_005B9EB9;  // 005B9EB5 jmp 0x005B9EB9
    }
    c.eax = 0u;  // 005B9EB7 xor eax, eax
loc_005B9EB9:
    c.eax = R32(c.eax);  // 005B9EB9 mov eax, [eax]
    Push(c, 0x26E40067u);  // 005B9EBB push 0x26E40067
    Push(c, c.eax);  // 005B9EC0 push eax
    CallAt(c, R32(0x922188u), 0x005B9EC7);  // 005B9EC1 call [0x00922188]
    Push(c, 0x40A00000u);  // 005B9EC7 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x005B9ED1);  // 005B9ECC call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 005B9ED1 add esp, 0x0C
    Push(c, 0x808A80u);  // 005B9ED4 push 0x808A80
    c.ecx = c.esp + 0x8u;  // 005B9ED9 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005B9EE2);  // 005B9EDD call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005B9EE2 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x864u);  // 005B9EE7 mov eax, [eax+0x864]
    Push(c, 0x0u);  // 005B9EED push 0x00
    Push(c, 0x0u);  // 005B9EEF push 0x00
    c.ecx = c.esp + 0xCu;  // 005B9EF1 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005B9EF5 push ecx
    Push(c, c.eax);  // 005B9EF6 push eax
    W32(c.esp + 0x24u, 0x0u);  // 005B9EF7 mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x92220Cu), 0x005B9F05);  // 005B9EFF call [0x0092220C]
    c.esi = c.esi | 0xFFFFFFFFu;  // 005B9F05 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 005B9F08 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005B9F0B lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005B9F0F mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005B9F18);  // 005B9F13 call 0x0011D640
    Push(c, 0x40000000u);  // 005B9F18 push 0x40000000
    CallAt(c, R32(0x922230u), 0x005B9F23);  // 005B9F1D call [0x00922230]
    { uint32_t ea = (uint32_t)(0x805AF8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005B9F23 fadd [0x00805AF8]
    FstpF(c, c.esp);  // 005B9F29 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005B9F31);  // 005B9F2C call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005B9F31 add esp, 0x04
    Push(c, 0x808A68u);  // 005B9F34 push 0x808A68
    c.ecx = c.esp + 0x8u;  // 005B9F39 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005B9F42);  // 005B9F3D call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005B9F42 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x840u);  // 005B9F48 mov eax, [edx+0x840]
    Push(c, 0x0u);  // 005B9F4E push 0x00
    Push(c, 0x0u);  // 005B9F50 push 0x00
    c.ecx = c.esp + 0xCu;  // 005B9F52 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005B9F56 push ecx
    Push(c, c.eax);  // 005B9F57 push eax
    W32(c.esp + 0x24u, 0x1u);  // 005B9F58 mov dword ptr [esp+0x24], 0x01
    CallAt(c, R32(0x92220Cu), 0x005B9F66);  // 005B9F60 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005B9F66 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005B9F69 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005B9F6D mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005B9F76);  // 005B9F71 call 0x0011D640
    Push(c, 0x3F800000u);  // 005B9F76 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x005B9F81);  // 005B9F7B call [0x00922230]
    { uint32_t ea = (uint32_t)(0x808880u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005B9F81 fadd [0x00808880]
    FstpF(c, c.esp);  // 005B9F87 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005B9F8F);  // 005B9F8A call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005B9F8F add esp, 0x04
    Push(c, 0x808A50u);  // 005B9F92 push 0x808A50
    c.ecx = c.esp + 0x8u;  // 005B9F97 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005B9FA0);  // 005B9F9B call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005B9FA0 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x848u);  // 005B9FA6 mov eax, [edx+0x848]
    Push(c, 0x0u);  // 005B9FAC push 0x00
    Push(c, 0x0u);  // 005B9FAE push 0x00
    c.ecx = c.esp + 0xCu;  // 005B9FB0 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005B9FB4 push ecx
    Push(c, c.eax);  // 005B9FB5 push eax
    W32(c.esp + 0x24u, 0x2u);  // 005B9FB6 mov dword ptr [esp+0x24], 0x02
    CallAt(c, R32(0x92220Cu), 0x005B9FC4);  // 005B9FBE call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005B9FC4 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005B9FC7 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005B9FCB mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005B9FD4);  // 005B9FCF call 0x0011D640
    Push(c, 0x40000000u);  // 005B9FD4 push 0x40000000
    CallAt(c, R32(0x922230u), 0x005B9FDF);  // 005B9FD9 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x805AF8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005B9FDF fadd [0x00805AF8]
    FstpF(c, c.esp);  // 005B9FE5 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005B9FED);  // 005B9FE8 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005B9FED add esp, 0x04
    Push(c, 0x8088B8u);  // 005B9FF0 push 0x8088B8
    c.ecx = c.esp + 0x8u;  // 005B9FF5 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005B9FFE);  // 005B9FF9 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005B9FFE mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x840u);  // 005BA004 mov eax, [edx+0x840]
    Push(c, 0x0u);  // 005BA00A push 0x00
    Push(c, 0x0u);  // 005BA00C push 0x00
    c.ecx = c.esp + 0xCu;  // 005BA00E lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005BA012 push ecx
    Push(c, c.eax);  // 005BA013 push eax
    W32(c.esp + 0x24u, 0x3u);  // 005BA014 mov dword ptr [esp+0x24], 0x03
    CallAt(c, R32(0x92220Cu), 0x005BA022);  // 005BA01C call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005BA022 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005BA025 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005BA029 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005BA032);  // 005BA02D call 0x0011D640
    Push(c, 0x40000000u);  // 005BA032 push 0x40000000
    CallAt(c, R32(0x922230u), 0x005BA03D);  // 005BA037 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x805AF8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005BA03D fadd [0x00805AF8]
    FstpF(c, c.esp);  // 005BA043 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005BA04B);  // 005BA046 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005BA04B add esp, 0x04
    Push(c, 0x8088FCu);  // 005BA04E push 0x8088FC
    c.ecx = c.esp + 0x8u;  // 005BA053 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005BA05C);  // 005BA057 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005BA05C mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x848u);  // 005BA062 mov eax, [edx+0x848]
    Push(c, 0x0u);  // 005BA068 push 0x00
    Push(c, 0x0u);  // 005BA06A push 0x00
    c.ecx = c.esp + 0xCu;  // 005BA06C lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005BA070 push ecx
    Push(c, c.eax);  // 005BA071 push eax
    W32(c.esp + 0x24u, 0x4u);  // 005BA072 mov dword ptr [esp+0x24], 0x04
    CallAt(c, R32(0x92220Cu), 0x005BA080);  // 005BA07A call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005BA080 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005BA083 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005BA087 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005BA090);  // 005BA08B call 0x0011D640
    Push(c, 0x3F800000u);  // 005BA090 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x005BA09B);  // 005BA095 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x808880u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005BA09B fadd [0x00808880]
    FstpF(c, c.esp);  // 005BA0A1 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005BA0A9);  // 005BA0A4 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005BA0A9 add esp, 0x04
    Push(c, 0x808868u);  // 005BA0AC push 0x808868
    c.ecx = c.esp + 0x8u;  // 005BA0B1 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005BA0BA);  // 005BA0B5 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005BA0BA mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x864u);  // 005BA0C0 mov eax, [edx+0x864]
    Push(c, 0x0u);  // 005BA0C6 push 0x00
    Push(c, 0x0u);  // 005BA0C8 push 0x00
    c.ecx = c.esp + 0xCu;  // 005BA0CA lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005BA0CE push ecx
    Push(c, c.eax);  // 005BA0CF push eax
    W32(c.esp + 0x24u, 0x5u);  // 005BA0D0 mov dword ptr [esp+0x24], 0x05
    CallAt(c, R32(0x92220Cu), 0x005BA0DE);  // 005BA0D8 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005BA0DE add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005BA0E1 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005BA0E5 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005BA0EE);  // 005BA0E9 call 0x0011D640
    Push(c, 0x40000000u);  // 005BA0EE push 0x40000000
    CallAt(c, R32(0x922230u), 0x005BA0F9);  // 005BA0F3 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x805AF8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005BA0F9 fadd [0x00805AF8]
    FstpF(c, c.esp);  // 005BA0FF fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005BA107);  // 005BA102 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005BA107 add esp, 0x04
    Push(c, 0x8088E4u);  // 005BA10A push 0x8088E4
    c.ecx = c.esp + 0x8u;  // 005BA10F lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005BA118);  // 005BA113 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005BA118 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x840u);  // 005BA11E mov eax, [edx+0x840]
    Push(c, 0x0u);  // 005BA124 push 0x00
    W32(c.esp + 0x18u, 0x6u);  // 005BA126 mov dword ptr [esp+0x18], 0x06
    Push(c, 0x0u);  // 005BA12E push 0x00
    c.ecx = c.esp + 0xCu;  // 005BA130 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005BA134 push ecx
    Push(c, c.eax);  // 005BA135 push eax
    CallAt(c, R32(0x92220Cu), 0x005BA13C);  // 005BA136 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005BA13C add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005BA13F lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005BA143 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005BA14C);  // 005BA147 call 0x0011D640
    Push(c, 0x3F800000u);  // 005BA14C push 0x3F800000
    CallAt(c, R32(0x922230u), 0x005BA157);  // 005BA151 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x808880u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005BA157 fadd [0x00808880]
    FstpF(c, c.esp);  // 005BA15D fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005BA165);  // 005BA160 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005BA165 add esp, 0x04
    Push(c, 0x8088CCu);  // 005BA168 push 0x8088CC
    c.ecx = c.esp + 0x8u;  // 005BA16D lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005BA176);  // 005BA171 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005BA176 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x848u);  // 005BA17C mov eax, [edx+0x848]
    Push(c, 0x0u);  // 005BA182 push 0x00
    Push(c, 0x0u);  // 005BA184 push 0x00
    c.ecx = c.esp + 0xCu;  // 005BA186 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005BA18A push ecx
    Push(c, c.eax);  // 005BA18B push eax
    W32(c.esp + 0x24u, 0x7u);  // 005BA18C mov dword ptr [esp+0x24], 0x07
    CallAt(c, R32(0x92220Cu), 0x005BA19A);  // 005BA194 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005BA19A add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005BA19D lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005BA1A1 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005BA1AA);  // 005BA1A5 call 0x0011D640
    Push(c, 0x40000000u);  // 005BA1AA push 0x40000000
    CallAt(c, R32(0x922230u), 0x005BA1B5);  // 005BA1AF call [0x00922230]
    { uint32_t ea = (uint32_t)(0x805AF8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005BA1B5 fadd [0x00805AF8]
    FstpF(c, c.esp);  // 005BA1BB fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005BA1C3);  // 005BA1BE call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005BA1C3 add esp, 0x04
    Push(c, 0x8088B8u);  // 005BA1C6 push 0x8088B8
    c.ecx = c.esp + 0x8u;  // 005BA1CB lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005BA1D4);  // 005BA1CF call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005BA1D4 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x840u);  // 005BA1DA mov eax, [edx+0x840]
    Push(c, 0x0u);  // 005BA1E0 push 0x00
    Push(c, 0x0u);  // 005BA1E2 push 0x00
    c.ecx = c.esp + 0xCu;  // 005BA1E4 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005BA1E8 push ecx
    Push(c, c.eax);  // 005BA1E9 push eax
    W32(c.esp + 0x24u, 0x8u);  // 005BA1EA mov dword ptr [esp+0x24], 0x08
    CallAt(c, R32(0x92220Cu), 0x005BA1F8);  // 005BA1F2 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005BA1F8 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005BA1FB lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005BA1FF mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005BA208);  // 005BA203 call 0x0011D640
    Push(c, 0x40000000u);  // 005BA208 push 0x40000000
    CallAt(c, R32(0x922230u), 0x005BA213);  // 005BA20D call [0x00922230]
    { uint32_t ea = (uint32_t)(0x805AF8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005BA213 fadd [0x00805AF8]
    FstpF(c, c.esp);  // 005BA219 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005BA221);  // 005BA21C call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005BA221 add esp, 0x04
    Push(c, 0x808A34u);  // 005BA224 push 0x808A34
    c.ecx = c.esp + 0x8u;  // 005BA229 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005BA232);  // 005BA22D call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005BA232 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x848u);  // 005BA238 mov eax, [edx+0x848]
    Push(c, 0x0u);  // 005BA23E push 0x00
    Push(c, 0x0u);  // 005BA240 push 0x00
    c.ecx = c.esp + 0xCu;  // 005BA242 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005BA246 push ecx
    Push(c, c.eax);  // 005BA247 push eax
    W32(c.esp + 0x24u, 0x9u);  // 005BA248 mov dword ptr [esp+0x24], 0x09
    CallAt(c, R32(0x92220Cu), 0x005BA256);  // 005BA250 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005BA256 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005BA259 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005BA25D mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005BA266);  // 005BA261 call 0x0011D640
    Push(c, 0x3F800000u);  // 005BA266 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x005BA271);  // 005BA26B call [0x00922230]
    { uint32_t ea = (uint32_t)(0x808880u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005BA271 fadd [0x00808880]
    FstpF(c, c.esp);  // 005BA277 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005BA27F);  // 005BA27A call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005BA27F add esp, 0x04
    Push(c, 0x808868u);  // 005BA282 push 0x808868
    c.ecx = c.esp + 0x8u;  // 005BA287 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005BA290);  // 005BA28B call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005BA290 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x864u);  // 005BA296 mov eax, [edx+0x864]
    Push(c, 0x0u);  // 005BA29C push 0x00
    Push(c, 0x0u);  // 005BA29E push 0x00
    c.ecx = c.esp + 0xCu;  // 005BA2A0 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005BA2A4 push ecx
    Push(c, c.eax);  // 005BA2A5 push eax
    W32(c.esp + 0x24u, 0xAu);  // 005BA2A6 mov dword ptr [esp+0x24], 0x0A
    CallAt(c, R32(0x92220Cu), 0x005BA2B4);  // 005BA2AE call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005BA2B4 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005BA2B7 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005BA2BB mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005BA2C4);  // 005BA2BF call 0x0011D640
    Push(c, 0x40000000u);  // 005BA2C4 push 0x40000000
    CallAt(c, R32(0x922230u), 0x005BA2CF);  // 005BA2C9 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x805AF8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005BA2CF fadd [0x00805AF8]
    FstpF(c, c.esp);  // 005BA2D5 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005BA2DD);  // 005BA2D8 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005BA2DD add esp, 0x04
    Push(c, 0x808A1Cu);  // 005BA2E0 push 0x808A1C
    c.ecx = c.esp + 0x8u;  // 005BA2E5 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005BA2EE);  // 005BA2E9 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005BA2EE mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x840u);  // 005BA2F4 mov eax, [edx+0x840]
    Push(c, 0x0u);  // 005BA2FA push 0x00
    Push(c, 0x0u);  // 005BA2FC push 0x00
    c.ecx = c.esp + 0xCu;  // 005BA2FE lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005BA302 push ecx
    Push(c, c.eax);  // 005BA303 push eax
    W32(c.esp + 0x24u, 0xBu);  // 005BA304 mov dword ptr [esp+0x24], 0x0B
    CallAt(c, R32(0x92220Cu), 0x005BA312);  // 005BA30C call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005BA312 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005BA315 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005BA319 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005BA322);  // 005BA31D call 0x0011D640
    Push(c, 0x3F800000u);  // 005BA322 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x005BA32D);  // 005BA327 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x808880u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005BA32D fadd [0x00808880]
    FstpF(c, c.esp);  // 005BA333 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005BA33B);  // 005BA336 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005BA33B add esp, 0x04
    Push(c, 0x8088CCu);  // 005BA33E push 0x8088CC
    c.ecx = c.esp + 0x8u;  // 005BA343 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005BA34C);  // 005BA347 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005BA34C mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x848u);  // 005BA352 mov eax, [edx+0x848]
    Push(c, 0x0u);  // 005BA358 push 0x00
    Push(c, 0x0u);  // 005BA35A push 0x00
    c.ecx = c.esp + 0xCu;  // 005BA35C lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005BA360 push ecx
    Push(c, c.eax);  // 005BA361 push eax
    W32(c.esp + 0x24u, 0xCu);  // 005BA362 mov dword ptr [esp+0x24], 0x0C
    CallAt(c, R32(0x92220Cu), 0x005BA370);  // 005BA36A call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005BA370 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005BA373 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005BA377 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005BA380);  // 005BA37B call 0x0011D640
    Push(c, 0x40000000u);  // 005BA380 push 0x40000000
    CallAt(c, R32(0x922230u), 0x005BA38B);  // 005BA385 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x805AF8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005BA38B fadd [0x00805AF8]
    FstpF(c, c.esp);  // 005BA391 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005BA399);  // 005BA394 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005BA399 add esp, 0x04
    Push(c, 0x8088B8u);  // 005BA39C push 0x8088B8
    c.ecx = c.esp + 0xCu;  // 005BA3A1 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005BA3AA);  // 005BA3A5 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005BA3AA mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x840u);  // 005BA3B0 mov eax, [edx+0x840]
    Push(c, 0x0u);  // 005BA3B6 push 0x00
    Push(c, 0x0u);  // 005BA3B8 push 0x00
    c.ecx = c.esp + 0x10u;  // 005BA3BA lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005BA3BE push ecx
    Push(c, c.eax);  // 005BA3BF push eax
    W32(c.esp + 0x24u, 0xDu);  // 005BA3C0 mov dword ptr [esp+0x24], 0x0D
    CallAt(c, R32(0x92220Cu), 0x005BA3CE);  // 005BA3C8 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005BA3CE add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 005BA3D1 lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, c.esi);  // 005BA3D5 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005BA3DE);  // 005BA3D9 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 005BA3DE mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 005BA3E2 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005BA3E9 pop esi
    c.esp = c.esp + 0x14u;  // 005BA3EA add esp, 0x14
    return Ret(c);  // 005BA3ED ret
}

// BroLvl_gela_Event1FuelDock_WaitFramesLoop_5C9560 (005C9560): the texts ent_event01_dock_npcs, trig_event01_fuel_dock, ent_event01_fuel_drum, pos_evnt01_dock_fire, barrel_exp, script_origin, fire_nightsmk_a150_xxlg_a, event2 complete; calls ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, BroLvl_gela_GetEntArray_ScrWait_NotifyName_trigger, Scr_WaitFrames, BroScr_DeathPhysicsLaunchNoForce, Scr_Wait, ScrWait_NotifyName, Scr_Free; the script interface's 0x922520, 0x9221C4, 0x922928, 0x92216C, 0x9221DC, 0x922B20, 0x9222F0, 0x922568, 0x922B90, 0x922558, 0x922540, 0x9221F4; a loop; an SEH frame
void BroLvl_gela_Event1FuelDock_WaitFramesLoop_5C9560(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005C9560 push 0xFFFFFFFF
    Push(c, 0x34FB9Du);  // 005C9562 push 0x34FB9D
    c.eax = R32(c.fs_base);  // 005C9567 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005C956D push eax
    W32(c.fs_base, c.esp);  // 005C956E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x50u;  // 005C9575 sub esp, 0x50
    Push(c, c.ebx);  // 005C9578 push ebx
    Push(c, c.ebp);  // 005C9579 push ebp
    c.ebx = 0u;  // 005C957A xor ebx, ebx
    Push(c, c.esi);  // 005C957C push esi
    Push(c, c.edi);  // 005C957D push edi
    W32(c.esp + 0x30u, c.ebx);  // 005C957E mov [esp+0x30], ebx
    W32(c.esp + 0x34u, c.ebx);  // 005C9582 mov [esp+0x34], ebx
    W32(c.esp + 0x38u, c.ebx);  // 005C9586 mov [esp+0x38], ebx
    c.edi = 0u;  // 005C958A xor edi, edi
    W32(c.esp + 0x68u, c.ebx);  // 005C958C mov [esp+0x68], ebx
    W32(c.esp + 0x18u, c.ebx);  // 005C9590 mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 005C9594 mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.edi);  // 005C9598 mov [esp+0x20], edi
    Push(c, 0x80A500u);  // 005C959C push 0x80A500
    c.ecx = c.esp + 0x14u;  // 005C95A1 lea ecx, [esp+0x14]
    W8(c.esp + 0x6Cu, uint8_t(0x1u));  // 005C95A5 mov byte ptr [esp+0x6C], 0x01
    CallAt(c, 0x0011EB50, 0x005C95AF);  // 005C95AA call 0x0011EB50
    Push(c, c.ebx);  // 005C95AF push ebx
    c.ecx = c.esp + 0x34u;  // 005C95B0 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 005C95B4 push ecx
    c.eax = 0x2D36ED4Eu;  // 005C95B5 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005C95BA push eax
    c.edx = c.esp + 0x1Cu;  // 005C95BB lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005C95BF push edx
    W8(c.esp + 0x78u, uint8_t(0x2u));  // 005C95C0 mov byte ptr [esp+0x78], 0x02
    CallAt(c, 0x0011F5D0, 0x005C95CA);  // 005C95C5 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005C95CA add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005C95CD lea ecx, [esp+0x10]
    W8(c.esp + 0x68u, uint8_t(0x1u));  // 005C95D1 mov byte ptr [esp+0x68], 0x01
    CallAt(c, 0x0011D640, 0x005C95DB);  // 005C95D6 call 0x0011D640
    c.ecx = R32(c.esp + 0x38u);  // 005C95DB mov ecx, [esp+0x38]
    c.eax = 0u;  // 005C95DF xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 005C95E3 setnle al
    if (c.eax == c.ebx) goto loc_005C9668;  // 005C95E8 jz 0x005C9668
    c.ebp = 0u;  // 005C95EA xor ebp, ebp
    c.esi = 0x1u;  // 005C95EC mov esi, 0x01
loc_005C95F1:
    c.eax = c.esi - 0x1u;  // 005C95F1 lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 005C95F6 jnb 0x005C9600
        c.eax = R32(c.esp + 0x30u);  // 005C95F8 mov eax, [esp+0x30]
        c.eax = c.eax + c.ebp;  // 005C95FC add eax, ebp
        goto loc_005C9615;  // 005C95FE jmp 0x005C9615
    }
    c.ecx = c.esi + 0x3u;  // 005C9600 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005C9603 push ecx
    Push(c, c.esi);  // 005C9604 push esi
    c.ecx = c.esp + 0x38u;  // 005C9605 lea ecx, [esp+0x38]
    CallAt(c, 0x00015A90, 0x005C960E);  // 005C9609 call 0x00015A90
    c.edx = R32(c.esp + 0x30u);  // 005C960E mov edx, [esp+0x30]
    c.eax = c.edx + c.ebp * 1;  // 005C9612 lea eax, [edx+ebp*1]
loc_005C9615:
    c.eax = R32(c.eax);  // 005C9615 mov eax, [eax]
    Push(c, c.ebx);  // 005C9617 push ebx
    Push(c, c.eax);  // 005C9618 push eax
    CallAt(c, R32(0x922520u), 0x005C961F);  // 005C9619 call [0x00922520]
    c.ebx = c.eax;  // 005C961F mov ebx, eax
    c.eax = c.esi - 0x1u;  // 005C9621 lea eax, [esi-0x01]
    c.esp = c.esp + 0x8u;  // 005C9624 add esp, 0x08
    if (c.eax < c.edi) {  // 005C9629 jnb 0x005C9633
        c.eax = R32(c.esp + 0x18u);  // 005C962B mov eax, [esp+0x18]
        c.eax = c.eax + c.ebp;  // 005C962F add eax, ebp
        goto loc_005C964C;  // 005C9631 jmp 0x005C964C
    }
    c.ecx = c.esi + 0x3u;  // 005C9633 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005C9636 push ecx
    Push(c, c.esi);  // 005C9637 push esi
    c.ecx = c.esp + 0x20u;  // 005C9638 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x005C9641);  // 005C963C call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 005C9641 mov edx, [esp+0x18]
    c.edi = R32(c.esp + 0x20u);  // 005C9645 mov edi, [esp+0x20]
    c.eax = c.edx + c.ebp * 1;  // 005C9649 lea eax, [edx+ebp*1]
loc_005C964C:
    W32(c.eax, c.ebx);  // 005C964C mov [eax], ebx
    c.ecx = R32(c.esp + 0x38u);  // 005C964E mov ecx, [esp+0x38]
    c.esi = c.esi + 1u;  // 005C9652 inc esi
    c.edx = 0u;  // 005C9653 xor edx, edx
    c.eax = c.esi - 0x1u;  // 005C9655 lea eax, [esi-0x01]
    c.ebp = c.ebp + 0x4u;  // 005C9658 add ebp, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 005C965D setl dl
    c.ebx = 0u;  // 005C9660 xor ebx, ebx
    c.eax = c.edx;  // 005C9662 mov eax, edx
    if (c.eax != 0) goto loc_005C95F1;  // 005C9666 jnz 0x005C95F1
loc_005C9668:
    Push(c, 0x80A4E8u);  // 005C9668 push 0x80A4E8
    c.ecx = c.esp + 0x14u;  // 005C966D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005C9676);  // 005C9671 call 0x0011EB50
    Push(c, c.ebx);  // 005C9676 push ebx
    Push(c, c.ebx);  // 005C9677 push ebx
    Push(c, c.ebx);  // 005C9678 push ebx
    c.eax = c.esp + 0x1Cu;  // 005C9679 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005C967D push 0xD786B4C
    Push(c, c.eax);  // 005C9682 push eax
    W8(c.esp + 0x7Cu, uint8_t(0x3u));  // 005C9683 mov byte ptr [esp+0x7C], 0x03
    CallAt(c, R32(0x9221C4u), 0x005C968E);  // 005C9688 call [0x009221C4]
    Push(c, 0xCu);  // 005C968E push 0x0C
    c.esi = c.eax;  // 005C9690 mov esi, eax
    CallAt(c, R32(0x922928u), 0x005C9698);  // 005C9692 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 005C9698 add esp, 0x18
    if (c.eax != c.ebx) {  // 005C969D jz 0x005C96B1
        W32(c.eax, 0x7F5BA0u);  // 005C969F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5BED60u);  // 005C96A5 mov dword ptr [eax+0x04], 0x5BED60
        W32(c.eax + 0x8u, c.esi);  // 005C96AC mov [eax+0x08], esi
        goto loc_005C96B3;  // 005C96AF jmp 0x005C96B3
    }
    c.eax = 0u;  // 005C96B1 xor eax, eax
loc_005C96B3:
    Push(c, c.ebx);  // 005C96B3 push ebx
    Push(c, c.eax);  // 005C96B4 push eax
    Push(c, c.esi);  // 005C96B5 push esi
    Push(c, c.ebx);  // 005C96B6 push ebx
    Push(c, c.ebx);  // 005C96B7 push ebx
    Push(c, c.ebx);  // 005C96B8 push ebx
    CallAt(c, R32(0x92216Cu), 0x005C96BF);  // 005C96B9 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005C96BF add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 005C96C2 lea ecx, [esp+0x10]
    W8(c.esp + 0x68u, uint8_t(0x1u));  // 005C96C6 mov byte ptr [esp+0x68], 0x01
    CallAt(c, 0x0011D640, 0x005C96D0);  // 005C96CB call 0x0011D640
    Push(c, c.ecx);  // 005C96D0 push ecx
    c.ecx = c.esp;  // 005C96D1 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005C96D3 mov [esp+0x18], esp
    Push(c, 0x80A4E8u);  // 005C96D7 push 0x80A4E8
    CallAt(c, 0x0011EB50, 0x005C96E1);  // 005C96DC call 0x0011EB50
    CallAt(c, 0x005BD720, 0x005C96E6);  // 005C96E1 call 0x005BD720
    c.esp = c.esp + 0x4u;  // 005C96E6 add esp, 0x04
    W32(c.esp + 0x24u, c.ebx);  // 005C96E9 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 005C96ED mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 005C96F1 mov [esp+0x2C], ebx
    Push(c, 0x80A4D0u);  // 005C96F5 push 0x80A4D0
    c.ecx = c.esp + 0x14u;  // 005C96FA lea ecx, [esp+0x14]
    W8(c.esp + 0x6Cu, uint8_t(0x4u));  // 005C96FE mov byte ptr [esp+0x6C], 0x04
    CallAt(c, 0x0011EB50, 0x005C9708);  // 005C9703 call 0x0011EB50
    Push(c, c.ebx);  // 005C9708 push ebx
    c.ecx = c.esp + 0x28u;  // 005C9709 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 005C970D push ecx
    c.eax = 0x2D36ED4Eu;  // 005C970E mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005C9713 push eax
    c.edx = c.esp + 0x1Cu;  // 005C9714 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005C9718 push edx
    W8(c.esp + 0x78u, uint8_t(0x5u));  // 005C9719 mov byte ptr [esp+0x78], 0x05
    CallAt(c, 0x0011F5D0, 0x005C9723);  // 005C971E call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005C9723 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005C9726 lea ecx, [esp+0x10]
    W8(c.esp + 0x68u, uint8_t(0x4u));  // 005C972A mov byte ptr [esp+0x68], 0x04
    CallAt(c, 0x0011D640, 0x005C9734);  // 005C972F call 0x0011D640
    Push(c, 0x80A4B8u);  // 005C9734 push 0x80A4B8
    c.ecx = c.esp + 0x14u;  // 005C9739 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005C9742);  // 005C973D call 0x0011EB50
    Push(c, c.ebx);  // 005C9742 push ebx
    Push(c, c.ebx);  // 005C9743 push ebx
    Push(c, c.ebx);  // 005C9744 push ebx
    c.eax = c.esp + 0x1Cu;  // 005C9745 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005C9749 push 0xD786B4C
    Push(c, c.eax);  // 005C974E push eax
    W8(c.esp + 0x7Cu, uint8_t(0x6u));  // 005C974F mov byte ptr [esp+0x7C], 0x06
    CallAt(c, R32(0x9221C4u), 0x005C975A);  // 005C9754 call [0x009221C4]
    c.esi = c.eax;  // 005C975A mov esi, eax
    c.esp = c.esp + 0x14u;  // 005C975C add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005C975F lea ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.esi);  // 005C9763 mov [esp+0x14], esi
    W8(c.esp + 0x68u, uint8_t(0x4u));  // 005C9767 mov byte ptr [esp+0x68], 0x04
    CallAt(c, 0x0011D640, 0x005C9771);  // 005C976C call 0x0011D640
    Push(c, 0x80A4ACu);  // 005C9771 push 0x80A4AC
    c.ecx = c.esp + 0x14u;  // 005C9776 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005C977F);  // 005C977A call 0x0011EB50
    Push(c, c.ebx);  // 005C977F push ebx
    Push(c, c.ebx);  // 005C9780 push ebx
    Push(c, c.ebx);  // 005C9781 push ebx
    c.ecx = c.esp + 0x1Cu;  // 005C9782 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005C9786 push ecx
    Push(c, c.esi);  // 005C9787 push esi
    W8(c.esp + 0x7Cu, uint8_t(0x7u));  // 005C9788 mov byte ptr [esp+0x7C], 0x07
    CallAt(c, R32(0x9221DCu), 0x005C9793);  // 005C978D call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005C9793 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005C9796 lea ecx, [esp+0x10]
    W8(c.esp + 0x68u, uint8_t(0x4u));  // 005C979A mov byte ptr [esp+0x68], 0x04
    CallAt(c, 0x0011D640, 0x005C97A4);  // 005C979F call 0x0011D640
    Push(c, c.ebx);  // 005C97A4 push ebx
    CallAt(c, 0x0011E540, 0x005C97AA);  // 005C97A5 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 005C97AA add esp, 0x04
    Push(c, 0x83AB88u);  // 005C97AD push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 005C97B2 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005C97BB);  // 005C97B6 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005C97BB mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x7F8u);  // 005C97C1 mov eax, [edx+0x7F8]
    Push(c, c.eax);  // 005C97C7 push eax
    c.ecx = c.esp + 0x58u;  // 005C97C8 lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 005C97CC push ecx
    W8(c.esp + 0x70u, uint8_t(0x8u));  // 005C97CD mov byte ptr [esp+0x70], 0x08
    CallAt(c, R32(0x922B20u), 0x005C97D8);  // 005C97D2 call [0x00922B20]
    c.edx = R32(c.eax);  // 005C97D8 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 005C97DA mov ecx, [eax+0x04]
    W32(c.esp + 0x44u, c.edx);  // 005C97DD mov [esp+0x44], edx
    c.edx = R32(c.eax + 0x8u);  // 005C97E1 mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x44u));  // 005C97E4 movss xmm2, dword ptr [esp+0x44]
    W32(c.esp + 0x48u, c.ecx);  // 005C97EA mov [esp+0x48], ecx
    LoadSS(c, 1, R32(c.esp + 0x48u));  // 005C97EE movss xmm1, dword ptr [esp+0x48]
    Push(c, c.ebx);  // 005C97F4 push ebx
    c.eax = c.esp + 0x54u;  // 005C97F5 lea eax, [esp+0x54]
    W32(c.esp + 0x50u, c.edx);  // 005C97F9 mov [esp+0x50], edx
    LoadSS(c, 0, R32(c.esp + 0x50u));  // 005C97FD movss xmm0, dword ptr [esp+0x50]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB9Cu));  // 005C9803 addss xmm0, [0x0083EB9C]
    Push(c, c.eax);  // 005C980B push eax
    c.ecx = c.esp + 0x20u;  // 005C980C lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005C9810 push ecx
    W32(c.esp + 0x5Cu, c.xmm[2].u[0]);  // 005C9811 movss [esp+0x5C], xmm2
    W32(c.esp + 0x60u, c.xmm[1].u[0]);  // 005C9817 movss [esp+0x60], xmm1
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 005C981D movss [esp+0x64], xmm0
    CallAt(c, R32(0x9222F0u), 0x005C9829);  // 005C9823 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 005C9829 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005C982C lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 005C9830 mov ebp, eax
    W8(c.esp + 0x68u, uint8_t(0x4u));  // 005C9832 mov byte ptr [esp+0x68], 0x04
    CallAt(c, 0x0011D640, 0x005C983C);  // 005C9837 call 0x0011D640
    c.eax = 0u;  // 005C983C xor eax, eax
    c.esi = 0u;  // 005C983E xor esi, esi
    SetLow8(c.eax, (int32_t(c.edi) > int32_t(c.ebx)) ? 1u : 0u);  // 005C9842 setnle al
    if (c.eax == c.ebx) goto loc_005C98AB;  // 005C9847 jz 0x005C98AB
    LoadSS(c, 0, R32(0x83F194u));  // 005C9849 movss xmm0, dword ptr [0x0083F194]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 005C9851 movss [esp+0x10], xmm0
    c.ebx = R32(c.esp + 0x10u);  // 005C9857 mov ebx, [esp+0x10]
    goto loc_005C9860;  // 005C985B jmp 0x005C9860
loc_005C9860:
    ua = c.esi; ub = c.edi;
    Push(c, c.ebx);  // 005C9862 push ebx
    Push(c, c.ecx);  // 005C9863 push ecx
    c.eax = c.esp;  // 005C9864 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005C9866 mov [esp+0x18], esp
    W32(c.eax, c.ebp);  // 005C986A mov [eax], ebp
    if (ua >= ub) {  // 005C986C jb 0x005C9883
        c.eax = c.esi + 0x1u;  // 005C986E lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 005C9871 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 005C9874 push ecx
        Push(c, c.eax);  // 005C9875 push eax
        c.ecx = c.esp + 0x28u;  // 005C9876 lea ecx, [esp+0x28]
        CallAt(c, 0x00015A90, 0x005C987F);  // 005C987A call 0x00015A90
        c.edi = R32(c.esp + 0x28u);  // 005C987F mov edi, [esp+0x28]
    }
    c.edx = R32(c.esp + 0x20u);  // 005C9883 mov edx, [esp+0x20]
    c.eax = c.edx + c.esi * 4;  // 005C9887 lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 005C988A mov eax, [eax]
    Push(c, c.ecx);  // 005C988C push ecx
    c.ecx = c.esp;  // 005C988D mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005C988F mov [esp+0x1C], esp
    W32(c.ecx, c.eax);  // 005C9893 mov [ecx], eax
    CallAt(c, 0x001285E0, 0x005C989A);  // 005C9895 call 0x001285E0
    c.esp = c.esp + 0xCu;  // 005C989A add esp, 0x0C
    c.esi = c.esi + 1u;  // 005C989D inc esi
    c.eax = 0u;  // 005C989E xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edi)) ? 1u : 0u);  // 005C98A2 setl al
    if (c.eax != 0) goto loc_005C9860;  // 005C98A7 jnz 0x005C9860
    c.ebx = 0u;  // 005C98A9 xor ebx, ebx
loc_005C98AB:
    c.ecx = R32(c.esp + 0x2Cu);  // 005C98AB mov ecx, [esp+0x2C]
    c.eax = 0u;  // 005C98AF xor eax, eax
    c.esi = 0u;  // 005C98B1 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 005C98B5 setnle al
    if (c.eax == c.ebx) goto loc_005C9901;  // 005C98BA jz 0x005C9901
    c.esp = c.esp;  // 005C98BC lea esp, [esp]
loc_005C98C0:
    if (c.esi < c.ecx) {  // 005C98C2 jnb 0x005C98CD
        c.ecx = R32(c.esp + 0x24u);  // 005C98C4 mov ecx, [esp+0x24]
        c.eax = c.ecx + c.esi * 4;  // 005C98C8 lea eax, [ecx+esi*4]
        goto loc_005C98E5;  // 005C98CB jmp 0x005C98E5
    }
    c.eax = c.esi + 0x1u;  // 005C98CD lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 005C98D0 lea edx, [eax+0x03]
    Push(c, c.edx);  // 005C98D3 push edx
    Push(c, c.eax);  // 005C98D4 push eax
    c.ecx = c.esp + 0x2Cu;  // 005C98D5 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x005C98DE);  // 005C98D9 call 0x00015A90
    c.eax = R32(c.esp + 0x24u);  // 005C98DE mov eax, [esp+0x24]
    c.eax = c.eax + c.esi * 4;  // 005C98E2 lea eax, [eax+esi*4]
loc_005C98E5:
    c.eax = R32(c.eax);  // 005C98E5 mov eax, [eax]
    Push(c, c.eax);  // 005C98E7 push eax
    CallAt(c, R32(0x922568u), 0x005C98EE);  // 005C98E8 call [0x00922568]
    c.ecx = R32(c.esp + 0x30u);  // 005C98EE mov ecx, [esp+0x30]
    c.esp = c.esp + 0x4u;  // 005C98F2 add esp, 0x04
    c.esi = c.esi + 1u;  // 005C98F5 inc esi
    c.eax = 0u;  // 005C98F6 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 005C98FA setl al
    if (c.eax != c.ebx) goto loc_005C98C0;  // 005C98FF jnz 0x005C98C0
loc_005C9901:
    Push(c, 0x3DCCCCCDu);  // 005C9901 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x005C990B);  // 005C9906 call 0x0011E4F0
    c.eax = 0u;  // 005C990B xor eax, eax
    c.esp = c.esp + 0x4u;  // 005C990D add esp, 0x04
    SetLow8(c.eax, (int32_t(c.edi) > int32_t(c.ebx)) ? 1u : 0u);  // 005C9912 setnle al
    if (c.eax == c.ebx) goto loc_005C99CB;  // 005C9917 jz 0x005C99CB
    c.ebp = 0u;  // 005C991D xor ebp, ebp
    c.esi = 0x1u;  // 005C991F mov esi, 0x01
loc_005C9924:
    c.xmm[0] = X86Xmm{};  // 005C9924 xorps xmm0, xmm0
    c.eax = c.esi - 0x1u;  // 005C9927 lea eax, [esi-0x01]
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005C992C movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 005C9932 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 005C9938 movss [esp+0x50], xmm0
    if (ua < ub) {  // 005C993E jnb 0x005C9949
        c.ecx = R32(c.esp + 0x18u);  // 005C9940 mov ecx, [esp+0x18]
        c.ebx = c.ecx + c.ebp * 1;  // 005C9944 lea ebx, [ecx+ebp*1]
        goto loc_005C9962;  // 005C9947 jmp 0x005C9962
    }
    c.edx = c.esi + 0x3u;  // 005C9949 lea edx, [esi+0x03]
    Push(c, c.edx);  // 005C994C push edx
    Push(c, c.esi);  // 005C994D push esi
    c.ecx = c.esp + 0x20u;  // 005C994E lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x005C9957);  // 005C9952 call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 005C9957 mov eax, [esp+0x18]
    c.edi = R32(c.esp + 0x20u);  // 005C995B mov edi, [esp+0x20]
    c.ebx = c.eax + c.ebp * 1;  // 005C995F lea ebx, [eax+ebp*1]
loc_005C9962:
    c.ecx = R32(c.ebx);  // 005C9962 mov ecx, [ebx]
    Push(c, c.ecx);  // 005C9964 push ecx
    CallAt(c, R32(0x922B90u), 0x005C996B);  // 005C9965 call [0x00922B90]
    c.eax = c.eax + 0x64u;  // 005C996B add eax, 0x64
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 005C996E cvtsi2ss xmm0, eax
    c.eax = c.esi - 0x1u;  // 005C9972 lea eax, [esi-0x01]
    c.esp = c.esp + 0x4u;  // 005C9975 add esp, 0x04
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 005C997A movss [esp+0x10], xmm0
    if (ua >= ub) {  // 005C9980 jb 0x005C999B
        c.edx = c.esi + 0x3u;  // 005C9982 lea edx, [esi+0x03]
        Push(c, c.edx);  // 005C9985 push edx
        Push(c, c.esi);  // 005C9986 push esi
        c.ecx = c.esp + 0x20u;  // 005C9987 lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x005C9990);  // 005C998B call 0x00015A90
        c.eax = R32(c.esp + 0x18u);  // 005C9990 mov eax, [esp+0x18]
        c.edi = R32(c.esp + 0x20u);  // 005C9994 mov edi, [esp+0x20]
        c.ebx = c.eax + c.ebp * 1;  // 005C9998 lea ebx, [eax+ebp*1]
    }
    c.edx = R32(c.esp + 0x10u);  // 005C999B mov edx, [esp+0x10]
    c.eax = R32(c.ebx);  // 005C999F mov eax, [ebx]
    c.ecx = c.esp + 0x48u;  // 005C99A1 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 005C99A5 push ecx
    Push(c, c.edx);  // 005C99A6 push edx
    Push(c, c.eax);  // 005C99A7 push eax
    CallAt(c, R32(0x922558u), 0x005C99AE);  // 005C99A8 call [0x00922558]
    c.esp = c.esp + 0xCu;  // 005C99AE add esp, 0x0C
    c.esi = c.esi + 1u;  // 005C99B1 inc esi
    c.ecx = 0u;  // 005C99B2 xor ecx, ecx
    c.eax = c.esi - 0x1u;  // 005C99B4 lea eax, [esi-0x01]
    c.ebp = c.ebp + 0x4u;  // 005C99B7 add ebp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.edi)) ? 1u : 0u);  // 005C99BC setl cl
    c.eax = c.ecx;  // 005C99BF mov eax, ecx
    if (c.eax != 0) goto loc_005C9924;  // 005C99C3 jnz 0x005C9924
    c.ebx = 0u;  // 005C99C9 xor ebx, ebx
loc_005C99CB:
    Push(c, 0x80A490u);  // 005C99CB push 0x80A490
    c.ecx = c.esp + 0x14u;  // 005C99D0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005C99D9);  // 005C99D4 call 0x0011EB50
    c.eax = R32(c.esp + 0x14u);  // 005C99D9 mov eax, [esp+0x14]
    Push(c, c.ebx);  // 005C99DD push ebx
    Push(c, c.ebx);  // 005C99DE push ebx
    Push(c, c.ebx);  // 005C99DF push ebx
    c.edx = c.esp + 0x1Cu;  // 005C99E0 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005C99E4 push edx
    Push(c, c.eax);  // 005C99E5 push eax
    W8(c.esp + 0x7Cu, uint8_t(0x9u));  // 005C99E6 mov byte ptr [esp+0x7C], 0x09
    CallAt(c, R32(0x9221DCu), 0x005C99F1);  // 005C99EB call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005C99F1 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005C99F4 lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 005C99F8 mov ebp, eax
    W8(c.esp + 0x68u, uint8_t(0x4u));  // 005C99FA mov byte ptr [esp+0x68], 0x04
    CallAt(c, 0x0011D640, 0x005C9A04);  // 005C99FF call 0x0011D640
    Push(c, 0x40000000u);  // 005C9A04 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x005C9A0E);  // 005C9A09 call 0x0011E4F0
    c.eax = 0u;  // 005C9A0E xor eax, eax
    c.esp = c.esp + 0x4u;  // 005C9A10 add esp, 0x04
    c.esi = 0u;  // 005C9A13 xor esi, esi
    SetLow8(c.eax, (int32_t(c.edi) > int32_t(c.ebx)) ? 1u : 0u);  // 005C9A17 setnle al
    if (c.eax == c.ebx) goto loc_005C9A61;  // 005C9A1C jz 0x005C9A61
    c.edi = c.edi;  // 005C9A1E mov edi, edi
loc_005C9A20:
    if (c.esi < c.edi) {  // 005C9A22 jnb 0x005C9A2D
        c.ecx = R32(c.esp + 0x18u);  // 005C9A24 mov ecx, [esp+0x18]
        c.eax = c.ecx + c.esi * 4;  // 005C9A28 lea eax, [ecx+esi*4]
        goto loc_005C9A49;  // 005C9A2B jmp 0x005C9A49
    }
    c.eax = c.esi + 0x1u;  // 005C9A2D lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 005C9A30 lea edx, [eax+0x03]
    Push(c, c.edx);  // 005C9A33 push edx
    Push(c, c.eax);  // 005C9A34 push eax
    c.ecx = c.esp + 0x20u;  // 005C9A35 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x005C9A3E);  // 005C9A39 call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 005C9A3E mov eax, [esp+0x18]
    c.edi = R32(c.esp + 0x20u);  // 005C9A42 mov edi, [esp+0x20]
    c.eax = c.eax + c.esi * 4;  // 005C9A46 lea eax, [eax+esi*4]
loc_005C9A49:
    c.eax = R32(c.eax);  // 005C9A49 mov eax, [eax]
    Push(c, c.eax);  // 005C9A4B push eax
    CallAt(c, R32(0x922540u), 0x005C9A52);  // 005C9A4C call [0x00922540]
    c.esp = c.esp + 0x4u;  // 005C9A52 add esp, 0x04
    c.esi = c.esi + 1u;  // 005C9A55 inc esi
    c.eax = 0u;  // 005C9A56 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edi)) ? 1u : 0u);  // 005C9A5A setl al
    if (c.eax != c.ebx) goto loc_005C9A20;  // 005C9A5F jnz 0x005C9A20
loc_005C9A61:
    c.eax = R32(0x921EBCu);  // 005C9A61 mov eax, [0x00921EBC]
    if (c.eax != c.ebx) {  // 005C9A68 jz 0x005C9A6F
        c.ecx = c.eax + 0x4u;  // 005C9A6A lea ecx, [eax+0x04]
        goto loc_005C9A71;  // 005C9A6D jmp 0x005C9A71
    }
    c.ecx = 0u;  // 005C9A6F xor ecx, ecx
loc_005C9A71:
    Push(c, 0x80A480u);  // 005C9A71 push 0x80A480
    Push(c, c.ecx);  // 005C9A76 push ecx
    c.ecx = R32(c.ecx);  // 005C9A77 mov ecx, [ecx]
    c.eax = c.esp;  // 005C9A79 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005C9A7B mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 005C9A7F mov [eax], ecx
    CallAt(c, 0x0011E750, 0x005C9A86);  // 005C9A81 call 0x0011E750
    Push(c, c.ebp);  // 005C9A86 push ebp
    CallAt(c, R32(0x9221F4u), 0x005C9A8D);  // 005C9A87 call [0x009221F4]
    c.eax = R32(c.esp + 0x30u);  // 005C9A8D mov eax, [esp+0x30]
    c.esp = c.esp + 0xCu;  // 005C9A91 add esp, 0x0C
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x68u, uint8_t(0x1u));  // 005C9A96 mov byte ptr [esp+0x68], 0x01
    if (ua != ub) {  // 005C9A9B jz 0x005C9AA6
        Push(c, c.eax);  // 005C9A9D push eax
        CallAt(c, 0x002F5E10, 0x005C9AA3);  // 005C9A9E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005C9AA3 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x18u);  // 005C9AA6 mov eax, [esp+0x18]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x68u, uint8_t(0x0u));  // 005C9AAC mov byte ptr [esp+0x68], 0x00
    if (ua != ub) {  // 005C9AB1 jz 0x005C9ABC
        Push(c, c.eax);  // 005C9AB3 push eax
        CallAt(c, 0x002F5E10, 0x005C9AB9);  // 005C9AB4 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005C9AB9 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x30u);  // 005C9ABC mov eax, [esp+0x30]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x68u, 0xFFFFFFFFu);  // 005C9AC2 mov dword ptr [esp+0x68], 0xFFFFFFFF
    if (ua != ub) {  // 005C9ACA jz 0x005C9AD5
        Push(c, c.eax);  // 005C9ACC push eax
        CallAt(c, 0x002F5E10, 0x005C9AD2);  // 005C9ACD call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005C9AD2 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x60u);  // 005C9AD5 mov ecx, [esp+0x60]
    c.edi = Pop(c);  // 005C9AD9 pop edi
    c.esi = Pop(c);  // 005C9ADA pop esi
    c.ebp = Pop(c);  // 005C9ADB pop ebp
    W32(c.fs_base, c.ecx);  // 005C9ADC mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005C9AE3 pop ebx
    c.esp = c.esp + 0x5Cu;  // 005C9AE4 add esp, 0x5C
    return Ret(c);  // 005C9AE7 ret
}

// BroLvl_gela_Event1DukwLanding_WaitTillLoop_5CA169 (005CA169): a piece of BroLvl_gela_Event1DukwLanding (+0x2B9); the texts GEL_E01L08_HAW_DismountMo, GEL_E02L01a_HAW_WeNeedToT, active, current, GEL_E02L01_HAW_KeepMoving; calls DynArray_Resize, ScriptString_FromText, ScriptString_Release, Scr_WaitTill; the script interface's 0x922928, 0x92216C, 0x922D14, 0x92220C, 0x922B20, 0x9222B4, 0x9222AC, 0x9222BC, 0x9222D4; a loop
void BroLvl_gela_Event1DukwLanding_WaitTillLoop_5CA169(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp;  // 005CA169 lea esp, [esp]
loc_005CA170:
    c.edi = c.ecx + 0x870u;  // 005CA170 lea edi, [ecx+0x870]
    c.ecx = R32(c.edi + 0x8u);  // 005CA176 mov ecx, [edi+0x08]
    c.eax = c.esi - 0x1u;  // 005CA179 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 005CA17E jb 0x005CA18C
        c.eax = c.esi + 0x3u;  // 005CA180 lea eax, [esi+0x03]
        Push(c, c.eax);  // 005CA183 push eax
        Push(c, c.esi);  // 005CA184 push esi
        c.ecx = c.edi;  // 005CA185 mov ecx, edi
        CallAt(c, 0x00015A90, 0x005CA18C);  // 005CA187 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005CA18C mov eax, [edi]
    c.edi = R32(c.eax + c.ebx * 1);  // 005CA18E mov edi, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 005CA191 add eax, ebx
    Push(c, 0xCu);  // 005CA193 push 0x0C
    CallAt(c, R32(0x922928u), 0x005CA19B);  // 005CA195 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005CA19B add esp, 0x04
    if (c.eax != 0) {  // 005CA1A0 jz 0x005CA1B4
        W32(c.eax, 0x7F5BA0u);  // 005CA1A2 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1A95A0u);  // 005CA1A8 mov dword ptr [eax+0x04], 0x1A95A0
        W32(c.eax + 0x8u, c.edi);  // 005CA1AF mov [eax+0x08], edi
        goto loc_005CA1B6;  // 005CA1B2 jmp 0x005CA1B6
    }
    c.eax = 0u;  // 005CA1B4 xor eax, eax
loc_005CA1B6:
    Push(c, 0x0u);  // 005CA1B6 push 0x00
    Push(c, c.eax);  // 005CA1B8 push eax
    Push(c, c.edi);  // 005CA1B9 push edi
    Push(c, 0x0u);  // 005CA1BA push 0x00
    Push(c, 0x0u);  // 005CA1BC push 0x00
    Push(c, 0x0u);  // 005CA1BE push 0x00
    CallAt(c, R32(0x92216Cu), 0x005CA1C6);  // 005CA1C0 call [0x0092216C]
    c.edi = R32(0x921EBCu);  // 005CA1C6 mov edi, [0x00921EBC]
    c.ecx = R32(c.edi + 0x878u);  // 005CA1CC mov ecx, [edi+0x878]
    c.edi = c.edi + 0x870u;  // 005CA1D2 add edi, 0x870
    c.eax = c.esi - 0x1u;  // 005CA1D8 lea eax, [esi-0x01]
    c.esp = c.esp + 0x18u;  // 005CA1DB add esp, 0x18
    if (c.eax >= c.ecx) {  // 005CA1E0 jb 0x005CA1EE
        c.ecx = c.esi + 0x3u;  // 005CA1E2 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 005CA1E5 push ecx
        Push(c, c.esi);  // 005CA1E6 push esi
        c.ecx = c.edi;  // 005CA1E7 mov ecx, edi
        CallAt(c, 0x00015A90, 0x005CA1EE);  // 005CA1E9 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005CA1EE mov eax, [edi]
    c.edx = R32(c.eax + c.ebx * 1);  // 005CA1F0 mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 005CA1F3 add eax, ebx
    Push(c, 0x1u);  // 005CA1F5 push 0x01
    Push(c, c.edx);  // 005CA1F7 push edx
    CallAt(c, R32(0x922D14u), 0x005CA1FE);  // 005CA1F8 call [0x00922D14]
    c.ecx = R32(0x921EBCu);  // 005CA1FE mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x878u);  // 005CA204 mov eax, [ecx+0x878]
    c.esp = c.esp + 0x8u;  // 005CA20A add esp, 0x08
    c.esi = c.esi + 1u;  // 005CA20D inc esi
    W32(c.esp + 0x14u, c.ecx);  // 005CA20E mov [esp+0x14], ecx
    c.ecx = 0u;  // 005CA212 xor ecx, ecx
    c.ebx = c.ebx + 0x4u;  // 005CA214 add ebx, 0x04
    c.edx = c.esi - 0x1u;  // 005CA217 lea edx, [esi-0x01]
    SetLow8(c.ecx, (int32_t(c.edx) < int32_t(c.eax)) ? 1u : 0u);  // 005CA21C setl cl
    c.eax = c.ecx;  // 005CA21F mov eax, ecx
    ua = c.eax;
    c.ecx = R32(c.esp + 0x14u);  // 005CA223 mov ecx, [esp+0x14]
    if (ua != 0) goto loc_005CA170;  // 005CA227 jnz 0x005CA170
    Push(c, 0x80A59Cu);  // 005CA22D push 0x80A59C
    c.ecx = c.esp + 0x14u;  // 005CA232 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CA23B);  // 005CA236 call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005CA23B mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x864u);  // 005CA240 mov eax, [eax+0x864]
    Push(c, 0x0u);  // 005CA246 push 0x00
    Push(c, 0x9BCFE79Fu);  // 005CA248 push 0x9BCFE79F
    c.ecx = c.esp + 0x18u;  // 005CA24D lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005CA251 push ecx
    Push(c, c.eax);  // 005CA252 push eax
    W32(c.esp + 0x4Cu, 0x6u);  // 005CA253 mov dword ptr [esp+0x4C], 0x06
    CallAt(c, R32(0x92220Cu), 0x005CA261);  // 005CA25B call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005CA261 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005CA264 lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.ebp);  // 005CA268 mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x005CA271);  // 005CA26C call 0x0011D640
    c.edx = R32(0x921EBCu);  // 005CA271 mov edx, [0x00921EBC]
    c.eax = 0x9BCFE79Fu;  // 005CA277 mov eax, 0x9BCFE79F
    Push(c, c.eax);  // 005CA27C push eax
    Push(c, c.ecx);  // 005CA27D push ecx
    c.ecx = R32(c.edx + 0x864u);  // 005CA27E mov ecx, [edx+0x864]
    c.eax = c.esp;  // 005CA284 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005CA286 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 005CA28A mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005CA291);  // 005CA28C call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005CA291 add esp, 0x08
    Push(c, 0x80A580u);  // 005CA294 push 0x80A580
    c.ecx = c.esp + 0x14u;  // 005CA299 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CA2A2);  // 005CA29D call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005CA2A2 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x864u);  // 005CA2A8 mov eax, [edx+0x864]
    Push(c, 0x0u);  // 005CA2AE push 0x00
    Push(c, 0x9BCFE79Fu);  // 005CA2B0 push 0x9BCFE79F
    c.ecx = c.esp + 0x18u;  // 005CA2B5 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005CA2B9 push ecx
    Push(c, c.eax);  // 005CA2BA push eax
    W32(c.esp + 0x4Cu, 0x7u);  // 005CA2BB mov dword ptr [esp+0x4C], 0x07
    CallAt(c, R32(0x92220Cu), 0x005CA2C9);  // 005CA2C3 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005CA2C9 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005CA2CC lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.ebp);  // 005CA2D0 mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x005CA2D9);  // 005CA2D4 call 0x0011D640
    c.edx = R32(0x921EBCu);  // 005CA2D9 mov edx, [0x00921EBC]
    c.eax = 0x9BCFE79Fu;  // 005CA2DF mov eax, 0x9BCFE79F
    Push(c, c.eax);  // 005CA2E4 push eax
    Push(c, c.ecx);  // 005CA2E5 push ecx
    c.ecx = R32(c.edx + 0x864u);  // 005CA2E6 mov ecx, [edx+0x864]
    c.eax = c.esp;  // 005CA2EC mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005CA2EE mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 005CA2F2 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005CA2F9);  // 005CA2F4 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005CA2F9 add esp, 0x08
    Push(c, 0x83AECCu);  // 005CA2FC push 0x83AECC
    c.ecx = c.esp + 0x14u;  // 005CA301 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CA30A);  // 005CA305 call 0x0011EB50
    c.esi = R32(0x921EBCu);  // 005CA30A mov esi, [0x00921EBC]
    c.eax = R32(c.esi + 0x888u);  // 005CA310 mov eax, [esi+0x888]
    c.esi = c.esi + 0x880u;  // 005CA316 add esi, 0x880
    ua = c.eax; ub = 0x2u;
    W32(c.esp + 0x3Cu, 0x8u);  // 005CA31F mov dword ptr [esp+0x3C], 0x08
    if (ua <= ub) {  // 005CA327 jnbe 0x005CA334
        Push(c, 0x6u);  // 005CA329 push 0x06
        Push(c, 0x3u);  // 005CA32B push 0x03
        c.ecx = c.esi;  // 005CA32D mov ecx, esi
        CallAt(c, 0x00015A90, 0x005CA334);  // 005CA32F call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005CA334 mov esi, [esi]
    c.edx = R32(c.esi + 0x8u);  // 005CA336 mov edx, [esi+0x08]
    c.esi = c.esi + 0x8u;  // 005CA339 add esi, 0x08
    Push(c, c.edx);  // 005CA33C push edx
    c.eax = c.esp + 0x2Cu;  // 005CA33D lea eax, [esp+0x2C]
    Push(c, c.eax);  // 005CA341 push eax
    CallAt(c, R32(0x922B20u), 0x005CA348);  // 005CA342 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005CA348 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 005CA34A mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005CA34D mov eax, [eax+0x08]
    W32(c.esp + 0x24u, c.ecx);  // 005CA350 mov [esp+0x24], ecx
    c.ecx = c.esp + 0x24u;  // 005CA354 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 005CA358 push ecx
    W32(c.esp + 0x2Cu, c.edx);  // 005CA359 mov [esp+0x2C], edx
    Push(c, 0x11794A01u);  // 005CA35D push 0x11794A01
    c.edx = c.esp + 0x20u;  // 005CA362 lea edx, [esp+0x20]
    Push(c, c.edx);  // 005CA366 push edx
    Push(c, 0x2u);  // 005CA367 push 0x02
    W32(c.esp + 0x3Cu, c.eax);  // 005CA369 mov [esp+0x3C], eax
    CallAt(c, R32(0x9222B4u), 0x005CA373);  // 005CA36D call [0x009222B4]
    c.esp = c.esp + 0x18u;  // 005CA373 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 005CA376 lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.ebp);  // 005CA37A mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x005CA383);  // 005CA37E call 0x0011D640
    Push(c, 0x83AECCu);  // 005CA383 push 0x83AECC
    c.ecx = c.esp + 0x14u;  // 005CA388 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CA391);  // 005CA38C call 0x0011EB50
    c.ebx = 0x9u;  // 005CA391 mov ebx, 0x09
    Push(c, 0x82DFEBu);  // 005CA396 push 0x82DFEB
    c.ecx = c.esp + 0x1Cu;  // 005CA39B lea ecx, [esp+0x1C]
    W32(c.esp + 0x40u, c.ebx);  // 005CA39F mov [esp+0x40], ebx
    CallAt(c, 0x0011EB50, 0x005CA3A8);  // 005CA3A3 call 0x0011EB50
    c.edi = c.eax;  // 005CA3A8 mov edi, eax
    c.esi = R32(0x921EBCu);  // 005CA3AA mov esi, [0x00921EBC]
    c.eax = R32(c.esi + 0x888u);  // 005CA3B0 mov eax, [esi+0x888]
    c.esi = c.esi + 0x880u;  // 005CA3B6 add esi, 0x880
    ua = c.eax;
    W8(c.esp + 0x3Cu, uint8_t(0xAu));  // 005CA3BE mov byte ptr [esp+0x3C], 0x0A
    if (int32_t(ua) == 0) {  // 005CA3C3 jnbe 0x005CA3D0
        Push(c, 0x4u);  // 005CA3C5 push 0x04
        Push(c, 0x1u);  // 005CA3C7 push 0x01
        c.ecx = c.esi;  // 005CA3C9 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005CA3D0);  // 005CA3CB call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005CA3D0 mov esi, [esi]
    c.eax = R32(c.esi);  // 005CA3D2 mov eax, [esi]
    Push(c, c.eax);  // 005CA3D4 push eax
    c.ecx = c.esp + 0x2Cu;  // 005CA3D5 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 005CA3D9 push ecx
    CallAt(c, R32(0x922B20u), 0x005CA3E0);  // 005CA3DA call [0x00922B20]
    c.edx = R32(c.eax);  // 005CA3E0 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 005CA3E2 mov ecx, [eax+0x04]
    W32(c.esp + 0x24u, c.edx);  // 005CA3E5 mov [esp+0x24], edx
    c.edx = R32(c.eax + 0x8u);  // 005CA3E9 mov edx, [eax+0x08]
    c.eax = c.esp + 0x24u;  // 005CA3EC lea eax, [esp+0x24]
    Push(c, c.eax);  // 005CA3F0 push eax
    W32(c.esp + 0x2Cu, c.ecx);  // 005CA3F1 mov [esp+0x2C], ecx
    Push(c, c.edi);  // 005CA3F5 push edi
    c.ecx = c.esp + 0x20u;  // 005CA3F6 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005CA3FA push ecx
    Push(c, 0x3u);  // 005CA3FB push 0x03
    W32(c.esp + 0x3Cu, c.edx);  // 005CA3FD mov [esp+0x3C], edx
    CallAt(c, R32(0x9222ACu), 0x005CA407);  // 005CA401 call [0x009222AC]
    c.esp = c.esp + 0x18u;  // 005CA407 add esp, 0x18
    c.ecx = c.esp + 0x18u;  // 005CA40A lea ecx, [esp+0x18]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 005CA40E mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x005CA417);  // 005CA412 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 005CA417 lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.ebp);  // 005CA41B mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x005CA424);  // 005CA41F call 0x0011D640
    Push(c, 0x83AECCu);  // 005CA424 push 0x83AECC
    c.ecx = c.esp + 0x14u;  // 005CA429 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CA432);  // 005CA42D call 0x0011EB50
    c.ebx = 0xBu;  // 005CA432 mov ebx, 0x0B
    Push(c, 0x82DFEBu);  // 005CA437 push 0x82DFEB
    c.ecx = c.esp + 0x1Cu;  // 005CA43C lea ecx, [esp+0x1C]
    W32(c.esp + 0x40u, c.ebx);  // 005CA440 mov [esp+0x40], ebx
    CallAt(c, 0x0011EB50, 0x005CA449);  // 005CA444 call 0x0011EB50
    c.edi = c.eax;  // 005CA449 mov edi, eax
    c.esi = R32(0x921EBCu);  // 005CA44B mov esi, [0x00921EBC]
    c.eax = R32(c.esi + 0x888u);  // 005CA451 mov eax, [esi+0x888]
    c.esi = c.esi + 0x880u;  // 005CA457 add esi, 0x880
    ua = c.eax; ub = 0x1u;
    W8(c.esp + 0x3Cu, uint8_t(0xCu));  // 005CA460 mov byte ptr [esp+0x3C], 0x0C
    if (ua <= ub) {  // 005CA465 jnbe 0x005CA472
        Push(c, 0x5u);  // 005CA467 push 0x05
        Push(c, 0x2u);  // 005CA469 push 0x02
        c.ecx = c.esi;  // 005CA46B mov ecx, esi
        CallAt(c, 0x00015A90, 0x005CA472);  // 005CA46D call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005CA472 mov esi, [esi]
    c.edx = R32(c.esi + 0x4u);  // 005CA474 mov edx, [esi+0x04]
    c.esi = c.esi + 0x4u;  // 005CA477 add esi, 0x04
    Push(c, c.edx);  // 005CA47A push edx
    c.eax = c.esp + 0x2Cu;  // 005CA47B lea eax, [esp+0x2C]
    Push(c, c.eax);  // 005CA47F push eax
    CallAt(c, R32(0x922B20u), 0x005CA486);  // 005CA480 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005CA486 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 005CA488 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005CA48B mov eax, [eax+0x08]
    W32(c.esp + 0x24u, c.ecx);  // 005CA48E mov [esp+0x24], ecx
    c.ecx = c.esp + 0x24u;  // 005CA492 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 005CA496 push ecx
    W32(c.esp + 0x2Cu, c.edx);  // 005CA497 mov [esp+0x2C], edx
    Push(c, c.edi);  // 005CA49B push edi
    c.edx = c.esp + 0x20u;  // 005CA49C lea edx, [esp+0x20]
    Push(c, c.edx);  // 005CA4A0 push edx
    Push(c, 0x4u);  // 005CA4A1 push 0x04
    W32(c.esp + 0x3Cu, c.eax);  // 005CA4A3 mov [esp+0x3C], eax
    CallAt(c, R32(0x9222ACu), 0x005CA4AD);  // 005CA4A7 call [0x009222AC]
    c.esp = c.esp + 0x18u;  // 005CA4AD add esp, 0x18
    c.ecx = c.esp + 0x18u;  // 005CA4B0 lea ecx, [esp+0x18]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 005CA4B4 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x005CA4BD);  // 005CA4B8 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 005CA4BD lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.ebp);  // 005CA4C1 mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x005CA4CA);  // 005CA4C5 call 0x0011D640
    Push(c, 0x83AECCu);  // 005CA4CA push 0x83AECC
    c.ecx = c.esp + 0x14u;  // 005CA4CF lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CA4D8);  // 005CA4D3 call 0x0011EB50
    c.ebx = 0xDu;  // 005CA4D8 mov ebx, 0x0D
    Push(c, 0x82DFEBu);  // 005CA4DD push 0x82DFEB
    c.ecx = c.esp + 0x1Cu;  // 005CA4E2 lea ecx, [esp+0x1C]
    W32(c.esp + 0x40u, c.ebx);  // 005CA4E6 mov [esp+0x40], ebx
    CallAt(c, 0x0011EB50, 0x005CA4EF);  // 005CA4EA call 0x0011EB50
    c.edi = c.eax;  // 005CA4EF mov edi, eax
    c.esi = R32(0x921EBCu);  // 005CA4F1 mov esi, [0x00921EBC]
    c.eax = R32(c.esi + 0x888u);  // 005CA4F7 mov eax, [esi+0x888]
    c.esi = c.esi + 0x880u;  // 005CA4FD add esi, 0x880
    ua = c.eax; ub = 0x2u;
    W8(c.esp + 0x3Cu, uint8_t(0xEu));  // 005CA506 mov byte ptr [esp+0x3C], 0x0E
    if (ua <= ub) {  // 005CA50B jnbe 0x005CA518
        Push(c, 0x6u);  // 005CA50D push 0x06
        Push(c, 0x3u);  // 005CA50F push 0x03
        c.ecx = c.esi;  // 005CA511 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005CA518);  // 005CA513 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005CA518 mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 005CA51A add eax, 0x08
    c.eax = R32(c.eax);  // 005CA51D mov eax, [eax]
    Push(c, c.eax);  // 005CA51F push eax
    c.ecx = c.esp + 0x2Cu;  // 005CA520 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 005CA524 push ecx
    CallAt(c, R32(0x922B20u), 0x005CA52B);  // 005CA525 call [0x00922B20]
    c.edx = R32(c.eax);  // 005CA52B mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 005CA52D mov ecx, [eax+0x04]
    W32(c.esp + 0x24u, c.edx);  // 005CA530 mov [esp+0x24], edx
    c.edx = R32(c.eax + 0x8u);  // 005CA534 mov edx, [eax+0x08]
    c.eax = c.esp + 0x24u;  // 005CA537 lea eax, [esp+0x24]
    Push(c, c.eax);  // 005CA53B push eax
    W32(c.esp + 0x2Cu, c.ecx);  // 005CA53C mov [esp+0x2C], ecx
    Push(c, c.edi);  // 005CA540 push edi
    c.ecx = c.esp + 0x20u;  // 005CA541 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005CA545 push ecx
    Push(c, 0x5u);  // 005CA546 push 0x05
    W32(c.esp + 0x3Cu, c.edx);  // 005CA548 mov [esp+0x3C], edx
    CallAt(c, R32(0x9222ACu), 0x005CA552);  // 005CA54C call [0x009222AC]
    c.esp = c.esp + 0x18u;  // 005CA552 add esp, 0x18
    c.ecx = c.esp + 0x18u;  // 005CA555 lea ecx, [esp+0x18]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 005CA559 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x005CA562);  // 005CA55D call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 005CA562 lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.ebp);  // 005CA566 mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x005CA56F);  // 005CA56A call 0x0011D640
    Push(c, 0x83AECCu);  // 005CA56F push 0x83AECC
    c.ecx = c.esp + 0x14u;  // 005CA574 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CA57D);  // 005CA578 call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 005CA57D lea edx, [esp+0x10]
    Push(c, c.edx);  // 005CA581 push edx
    Push(c, 0x1u);  // 005CA582 push 0x01
    W32(c.esp + 0x44u, 0xFu);  // 005CA584 mov dword ptr [esp+0x44], 0x0F
    CallAt(c, R32(0x9222BCu), 0x005CA592);  // 005CA58C call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 005CA592 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 005CA595 lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.ebp);  // 005CA599 mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x005CA5A2);  // 005CA59D call 0x0011D640
    Push(c, 0x83AE6Cu);  // 005CA5A2 push 0x83AE6C
    c.ecx = c.esp + 0x14u;  // 005CA5A7 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CA5B0);  // 005CA5AB call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 005CA5B0 lea eax, [esp+0x10]
    Push(c, c.eax);  // 005CA5B4 push eax
    Push(c, 0x2u);  // 005CA5B5 push 0x02
    W32(c.esp + 0x44u, 0x10u);  // 005CA5B7 mov dword ptr [esp+0x44], 0x10
    CallAt(c, R32(0x9222BCu), 0x005CA5C5);  // 005CA5BF call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 005CA5C5 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 005CA5C8 lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.ebp);  // 005CA5CC mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x005CA5D5);  // 005CA5D0 call 0x0011D640
    Push(c, 0x83AE6Cu);  // 005CA5D5 push 0x83AE6C
    c.ecx = c.esp + 0x14u;  // 005CA5DA lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CA5E3);  // 005CA5DE call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 005CA5E3 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005CA5E7 push ecx
    Push(c, 0x3u);  // 005CA5E8 push 0x03
    W32(c.esp + 0x44u, 0x11u);  // 005CA5EA mov dword ptr [esp+0x44], 0x11
    CallAt(c, R32(0x9222BCu), 0x005CA5F8);  // 005CA5F2 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 005CA5F8 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 005CA5FB lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.ebp);  // 005CA5FF mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x005CA608);  // 005CA603 call 0x0011D640
    Push(c, 0x83AE6Cu);  // 005CA608 push 0x83AE6C
    c.ecx = c.esp + 0x14u;  // 005CA60D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CA616);  // 005CA611 call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 005CA616 lea edx, [esp+0x10]
    Push(c, c.edx);  // 005CA61A push edx
    Push(c, 0x4u);  // 005CA61B push 0x04
    W32(c.esp + 0x44u, 0x12u);  // 005CA61D mov dword ptr [esp+0x44], 0x12
    CallAt(c, R32(0x9222BCu), 0x005CA62B);  // 005CA625 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 005CA62B add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 005CA62E lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.ebp);  // 005CA632 mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x005CA63B);  // 005CA636 call 0x0011D640
    Push(c, 0x83AE6Cu);  // 005CA63B push 0x83AE6C
    c.ecx = c.esp + 0x14u;  // 005CA640 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CA649);  // 005CA644 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 005CA649 lea eax, [esp+0x10]
    Push(c, c.eax);  // 005CA64D push eax
    Push(c, 0x5u);  // 005CA64E push 0x05
    W32(c.esp + 0x44u, 0x13u);  // 005CA650 mov dword ptr [esp+0x44], 0x13
    CallAt(c, R32(0x9222BCu), 0x005CA65E);  // 005CA658 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 005CA65E add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 005CA661 lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.ebp);  // 005CA665 mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x005CA66E);  // 005CA669 call 0x0011D640
    Push(c, 0x2u);  // 005CA66E push 0x02
    CallAt(c, R32(0x9222D4u), 0x005CA676);  // 005CA670 call [0x009222D4]
    c.esp = c.esp + 0x4u;  // 005CA676 add esp, 0x04
    Push(c, 0x80A564u);  // 005CA679 push 0x80A564
    c.ecx = c.esp + 0x18u;  // 005CA67E lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005CA687);  // 005CA682 call 0x0011EB50
    c.ecx = R32(0x921EBCu);  // 005CA687 mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x864u);  // 005CA68D mov eax, [ecx+0x864]
    Push(c, 0x0u);  // 005CA693 push 0x00
    Push(c, 0x9BCFE79Fu);  // 005CA695 push 0x9BCFE79F
    c.edx = c.esp + 0x1Cu;  // 005CA69A lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005CA69E push edx
    Push(c, c.eax);  // 005CA69F push eax
    W32(c.esp + 0x4Cu, 0x14u);  // 005CA6A0 mov dword ptr [esp+0x4C], 0x14
    CallAt(c, R32(0x92220Cu), 0x005CA6AE);  // 005CA6A8 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005CA6AE add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 005CA6B1 lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.ebp);  // 005CA6B5 mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x005CA6BE);  // 005CA6B9 call 0x0011D640
    c.eax = 0x9BCFE79Fu;  // 005CA6BE mov eax, 0x9BCFE79F
    Push(c, c.eax);  // 005CA6C3 push eax
    Push(c, c.ecx);  // 005CA6C4 push ecx
    c.ecx = R32(0x921EBCu);  // 005CA6C5 mov ecx, [0x00921EBC]
    c.edx = R32(c.ecx + 0x864u);  // 005CA6CB mov edx, [ecx+0x864]
    c.eax = c.esp;  // 005CA6D1 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005CA6D3 mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 005CA6D7 mov [eax], edx
    CallAt(c, 0x0011E570, 0x005CA6DE);  // 005CA6D9 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005CA6DE add esp, 0x08
    c.ecx = R32(c.esp + 0x34u);  // 005CA6E1 mov ecx, [esp+0x34]
    c.edi = Pop(c);  // 005CA6E5 pop edi
    c.esi = Pop(c);  // 005CA6E6 pop esi
    c.ebp = Pop(c);  // 005CA6E7 pop ebp
    W32(c.fs_base, c.ecx);  // 005CA6E8 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005CA6EF pop ebx
    c.esp = c.esp + 0x30u;  // 005CA6F0 add esp, 0x30
    return Ret(c);  // 005CA6F3 ret
}

// BroLvl_gela_Event2MgNest1_WaitTillLoop_5CA700 (005CA700): the texts trig_evnt02_mg_nest_1, npc_event01_beach_targets, stop event 2 drone death, npc_event02_mg_nest_1, targetname, nod_event02_mg_nest_1, trig_evnt02_kcheck210, 220, done, obj 1 - mg nest cleared, event 2 mg C neutralized, SQD_DEN_ALC_01_AllClearSa, BAN_BLO_Takethatyabasta; calls ScriptString_FromText, BroLvl_gela_WaitTriggerOff, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, Scr_HashName, ScrArray_AppendEntityList, DynArray_ReserveInt0_PROLOGUE, BroLvl_gela_DelayedTriggerOff_Wait_5C30F0, BroLvl_gela_SetFriendlyChain, Scr_WaitTill, Scr_Free; the script interface's 0x922B90, 0x922558, 0x9221A4, 0x922220, 0x922688, 0x92268C, 0x9222BC, 0x92220C; a loop; an SEH frame
void BroLvl_gela_Event2MgNest1_WaitTillLoop_5CA700(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005CA700 push 0xFFFFFFFF
    Push(c, 0x34FD0Fu);  // 005CA702 push 0x34FD0F
    c.eax = R32(c.fs_base);  // 005CA707 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005CA70D push eax
    W32(c.fs_base, c.esp);  // 005CA70E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 005CA715 sub esp, 0x38
    Push(c, c.ebx);  // 005CA718 push ebx
    Push(c, c.ebp);  // 005CA719 push ebp
    Push(c, c.esi);  // 005CA71A push esi
    Push(c, c.edi);  // 005CA71B push edi
    Push(c, c.ecx);  // 005CA71C push ecx
    c.ecx = c.esp;  // 005CA71D mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005CA71F mov [esp+0x14], esp
    Push(c, 0x80A6C0u);  // 005CA723 push 0x80A6C0
    CallAt(c, 0x0011EB50, 0x005CA72D);  // 005CA728 call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005CA732);  // 005CA72D call 0x005BD600
    c.ebp = 0u;  // 005CA732 xor ebp, ebp
    c.esp = c.esp + 0x4u;  // 005CA734 add esp, 0x04
    W32(c.esp + 0x24u, c.ebp);  // 005CA737 mov [esp+0x24], ebp
    W32(c.esp + 0x28u, c.ebp);  // 005CA73B mov [esp+0x28], ebp
    W32(c.esp + 0x2Cu, c.ebp);  // 005CA73F mov [esp+0x2C], ebp
    Push(c, 0x80A6A4u);  // 005CA743 push 0x80A6A4
    c.ecx = c.esp + 0x14u;  // 005CA748 lea ecx, [esp+0x14]
    W32(c.esp + 0x54u, c.ebp);  // 005CA74C mov [esp+0x54], ebp
    CallAt(c, 0x0011EB50, 0x005CA755);  // 005CA750 call 0x0011EB50
    Push(c, c.ebp);  // 005CA755 push ebp
    c.ecx = c.esp + 0x28u;  // 005CA756 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 005CA75A push ecx
    c.eax = 0x2D36ED4Eu;  // 005CA75B mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005CA760 push eax
    c.edx = c.esp + 0x1Cu;  // 005CA761 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005CA765 push edx
    W8(c.esp + 0x60u, uint8_t(0x1u));  // 005CA766 mov byte ptr [esp+0x60], 0x01
    CallAt(c, 0x0011F5D0, 0x005CA770);  // 005CA76B call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005CA770 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005CA773 lea ecx, [esp+0x10]
    W8(c.esp + 0x50u, uint8_t(0x0u));  // 005CA777 mov byte ptr [esp+0x50], 0x00
    CallAt(c, 0x0011D640, 0x005CA781);  // 005CA77C call 0x0011D640
    c.ecx = R32(c.esp + 0x2Cu);  // 005CA781 mov ecx, [esp+0x2C]
    c.eax = 0u;  // 005CA785 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 005CA789 setnle al
    if (c.eax == c.ebp) goto loc_005CA84B;  // 005CA78E jz 0x005CA84B
    c.edi = 0u;  // 005CA794 xor edi, edi
    c.esi = 0x1u;  // 005CA796 mov esi, 0x01
    goto loc_005CA7A0;  // 005CA79B jmp 0x005CA7A0
loc_005CA7A0:
    c.xmm[0] = X86Xmm{};  // 005CA7A0 xorps xmm0, xmm0
    c.ebx = c.esi - 0x1u;  // 005CA7A3 lea ebx, [esi-0x01]
    ua = c.ebx; ub = c.ecx;
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 005CA7A8 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005CA7AE movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005CA7B4 movss [esp+0x44], xmm0
    if (ua < ub) {  // 005CA7BA jnb 0x005CA7C4
        c.eax = R32(c.esp + 0x24u);  // 005CA7BC mov eax, [esp+0x24]
        c.eax = c.eax + c.edi;  // 005CA7C0 add eax, edi
        goto loc_005CA7D9;  // 005CA7C2 jmp 0x005CA7D9
    }
    c.ecx = c.esi + 0x3u;  // 005CA7C4 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005CA7C7 push ecx
    Push(c, c.esi);  // 005CA7C8 push esi
    c.ecx = c.esp + 0x2Cu;  // 005CA7C9 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x005CA7D2);  // 005CA7CD call 0x00015A90
    c.edx = R32(c.esp + 0x24u);  // 005CA7D2 mov edx, [esp+0x24]
    c.eax = c.edi + c.edx * 1;  // 005CA7D6 lea eax, [edi+edx*1]
loc_005CA7D9:
    c.eax = R32(c.eax);  // 005CA7D9 mov eax, [eax]
    Push(c, c.eax);  // 005CA7DB push eax
    CallAt(c, R32(0x922B90u), 0x005CA7E2);  // 005CA7DC call [0x00922B90]
    c.eax = c.eax + 0x64u;  // 005CA7E2 add eax, 0x64
    W32(c.esp + 0x18u, c.eax);  // 005CA7E5 mov [esp+0x18], eax
    c.eax = R32(c.esp + 0x30u);  // 005CA7E9 mov eax, [esp+0x30]
    c.esp = c.esp + 0x4u;  // 005CA7ED add esp, 0x04
    if (c.ebx < c.eax) {  // 005CA7F2 jnb 0x005CA7FD
        c.ecx = R32(c.esp + 0x24u);  // 005CA7F4 mov ecx, [esp+0x24]
        c.eax = c.edi + c.ecx * 1;  // 005CA7F8 lea eax, [edi+ecx*1]
        goto loc_005CA811;  // 005CA7FB jmp 0x005CA811
    }
    c.edx = c.esi + 0x3u;  // 005CA7FD lea edx, [esi+0x03]
    Push(c, c.edx);  // 005CA800 push edx
    Push(c, c.esi);  // 005CA801 push esi
    c.ecx = c.esp + 0x2Cu;  // 005CA802 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x005CA80B);  // 005CA806 call 0x00015A90
    c.eax = R32(c.esp + 0x24u);  // 005CA80B mov eax, [esp+0x24]
    c.eax = c.eax + c.edi;  // 005CA80F add eax, edi
loc_005CA811:
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 005CA811 fild [esp+0x14]
    c.eax = R32(c.eax);  // 005CA815 mov eax, [eax]
    c.ecx = c.esp + 0x3Cu;  // 005CA817 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 005CA81B push ecx
    FstpF(c, c.esp + 0x18u);  // 005CA81C fstp [esp+0x18]
    c.edx = R32(c.esp + 0x18u);  // 005CA820 mov edx, [esp+0x18]
    Push(c, c.edx);  // 005CA824 push edx
    Push(c, c.eax);  // 005CA825 push eax
    CallAt(c, R32(0x922558u), 0x005CA82C);  // 005CA826 call [0x00922558]
    c.ecx = R32(c.esp + 0x38u);  // 005CA82C mov ecx, [esp+0x38]
    c.esp = c.esp + 0xCu;  // 005CA830 add esp, 0x0C
    c.esi = c.esi + 1u;  // 005CA833 inc esi
    c.edx = 0u;  // 005CA834 xor edx, edx
    c.eax = c.esi - 0x1u;  // 005CA836 lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 005CA839 add edi, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 005CA83E setl dl
    c.eax = c.edx;  // 005CA841 mov eax, edx
    if (c.eax != c.ebp) goto loc_005CA7A0;  // 005CA845 jnz 0x005CA7A0
loc_005CA84B:
    c.esi = R32(0x921EBCu);  // 005CA84B mov esi, [0x00921EBC]
    if (c.esi != c.ebp) {  // 005CA853 jz 0x005CA85A
        c.esi = c.esi + 0x4u;  // 005CA855 add esi, 0x04
        goto loc_005CA85C;  // 005CA858 jmp 0x005CA85C
    }
    c.esi = 0u;  // 005CA85A xor esi, esi
loc_005CA85C:
    c.eax = c.esp + 0x14u;  // 005CA85C lea eax, [esp+0x14]
    Push(c, 0x808F98u);  // 005CA860 push 0x808F98
    Push(c, c.eax);  // 005CA865 push eax
    CallAt(c, 0x0011D890, 0x005CA86B);  // 005CA866 call 0x0011D890
    c.eax = R32(c.eax);  // 005CA86B mov eax, [eax]
    c.ecx = R32(c.esi);  // 005CA86D mov ecx, [esi]
    Push(c, c.eax);  // 005CA86F push eax
    Push(c, c.ecx);  // 005CA870 push ecx
    CallAt(c, R32(0x9221A4u), 0x005CA877);  // 005CA871 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 005CA877 add esp, 0x10
    W32(c.esp + 0x18u, c.ebp);  // 005CA87A mov [esp+0x18], ebp
    W32(c.esp + 0x1Cu, c.ebp);  // 005CA87E mov [esp+0x1C], ebp
    W32(c.esp + 0x20u, c.ebp);  // 005CA882 mov [esp+0x20], ebp
    W32(c.esp + 0x30u, c.ebp);  // 005CA886 mov [esp+0x30], ebp
    W32(c.esp + 0x34u, c.ebp);  // 005CA88A mov [esp+0x34], ebp
    W32(c.esp + 0x38u, c.ebp);  // 005CA88E mov [esp+0x38], ebp
    Push(c, 0x80A68Cu);  // 005CA892 push 0x80A68C
    c.ecx = c.esp + 0x14u;  // 005CA897 lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0x3u));  // 005CA89B mov byte ptr [esp+0x54], 0x03
    CallAt(c, 0x0011EB50, 0x005CA8A5);  // 005CA8A0 call 0x0011EB50
    Push(c, c.ebp);  // 005CA8A5 push ebp
    c.ecx = c.esp + 0x1Cu;  // 005CA8A6 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005CA8AA push ecx
    c.eax = 0x2D36ED4Eu;  // 005CA8AB mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005CA8B0 push eax
    c.edx = c.esp + 0x1Cu;  // 005CA8B1 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005CA8B5 push edx
    W8(c.esp + 0x60u, uint8_t(0x4u));  // 005CA8B6 mov byte ptr [esp+0x60], 0x04
    CallAt(c, 0x0011F5D0, 0x005CA8C0);  // 005CA8BB call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005CA8C0 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005CA8C3 lea ecx, [esp+0x10]
    W8(c.esp + 0x50u, uint8_t(0x3u));  // 005CA8C7 mov byte ptr [esp+0x50], 0x03
    CallAt(c, 0x0011D640, 0x005CA8D1);  // 005CA8CC call 0x0011D640
    Push(c, 0x82DDA8u);  // 005CA8D1 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 005CA8D6 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005CA8DF);  // 005CA8DA call 0x0011EB50
    SetLow8(c.ebx, 0x5u);  // 005CA8DF mov bl, 0x05
    Push(c, 0x80A674u);  // 005CA8E1 push 0x80A674
    c.ecx = c.esp + 0x14u;  // 005CA8E6 lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 005CA8EA mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011EB50, 0x005CA8F3);  // 005CA8EE call 0x0011EB50
    c.eax = c.esp + 0x30u;  // 005CA8F3 lea eax, [esp+0x30]
    Push(c, c.eax);  // 005CA8F7 push eax
    c.ecx = c.esp + 0x18u;  // 005CA8F8 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005CA8FC push ecx
    c.edx = c.esp + 0x18u;  // 005CA8FD lea edx, [esp+0x18]
    Push(c, c.edx);  // 005CA901 push edx
    W8(c.esp + 0x5Cu, uint8_t(0x6u));  // 005CA902 mov byte ptr [esp+0x5C], 0x06
    CallAt(c, 0x0011F1B0, 0x005CA90C);  // 005CA907 call 0x0011F1B0
    c.esp = c.esp + 0xCu;  // 005CA90C add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 005CA90F lea ecx, [esp+0x10]
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 005CA913 mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x005CA91C);  // 005CA917 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 005CA91C lea ecx, [esp+0x14]
    W8(c.esp + 0x50u, uint8_t(0x3u));  // 005CA920 mov byte ptr [esp+0x50], 0x03
    CallAt(c, 0x0011D640, 0x005CA92A);  // 005CA925 call 0x0011D640
    c.eax = R32(c.esp + 0x20u);  // 005CA92A mov eax, [esp+0x20]
    c.ecx = 0u;  // 005CA92E xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 005CA932 setnle cl
    if (c.ecx == c.ebp) goto loc_005CA9EA;  // 005CA937 jz 0x005CA9EA
    c.edi = 0u;  // 005CA93D xor edi, edi
    c.esi = 0x1u;  // 005CA93F mov esi, 0x01
loc_005CA944:
    c.ebx = c.esi - 0x1u;  // 005CA944 lea ebx, [esi-0x01]
    if (c.ebx < c.eax) {  // 005CA949 jnb 0x005CA953
        c.eax = R32(c.esp + 0x18u);  // 005CA94B mov eax, [esp+0x18]
        c.eax = c.eax + c.edi;  // 005CA94F add eax, edi
        goto loc_005CA968;  // 005CA951 jmp 0x005CA968
    }
    c.ecx = c.esi + 0x3u;  // 005CA953 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005CA956 push ecx
    Push(c, c.esi);  // 005CA957 push esi
    c.ecx = c.esp + 0x20u;  // 005CA958 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x005CA961);  // 005CA95C call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 005CA961 mov edx, [esp+0x18]
    c.eax = c.edi + c.edx * 1;  // 005CA965 lea eax, [edi+edx*1]
loc_005CA968:
    c.eax = R32(c.eax);  // 005CA968 mov eax, [eax]
    Push(c, c.eax);  // 005CA96A push eax
    CallAt(c, R32(0x922220u), 0x005CA971);  // 005CA96B call [0x00922220]
    c.esp = c.esp + 0x4u;  // 005CA971 add esp, 0x04
    if (c.eax == 0) goto loc_005CA9CE;  // 005CA976 jz 0x005CA9CE
    if (c.ebx < R32(c.esp + 0x38u)) {  // 005CA97C jnb 0x005CA987
        c.eax = R32(c.esp + 0x30u);  // 005CA97E mov eax, [esp+0x30]
        c.ebp = c.edi + c.eax * 1;  // 005CA982 lea ebp, [edi+eax*1]
        goto loc_005CA99C;  // 005CA985 jmp 0x005CA99C
    }
    c.ecx = c.esi + 0x3u;  // 005CA987 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005CA98A push ecx
    Push(c, c.esi);  // 005CA98B push esi
    c.ecx = c.esp + 0x38u;  // 005CA98C lea ecx, [esp+0x38]
    CallAt(c, 0x0045D480, 0x005CA995);  // 005CA990 call 0x0045D480
    c.edx = R32(c.esp + 0x30u);  // 005CA995 mov edx, [esp+0x30]
    c.ebp = c.edi + c.edx * 1;  // 005CA999 lea ebp, [edi+edx*1]
loc_005CA99C:
    if (c.ebx < R32(c.esp + 0x20u)) {  // 005CA9A0 jnb 0x005CA9AA
        c.eax = R32(c.esp + 0x18u);  // 005CA9A2 mov eax, [esp+0x18]
        c.eax = c.eax + c.edi;  // 005CA9A6 add eax, edi
        goto loc_005CA9BF;  // 005CA9A8 jmp 0x005CA9BF
    }
    c.ecx = c.esi + 0x3u;  // 005CA9AA lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005CA9AD push ecx
    Push(c, c.esi);  // 005CA9AE push esi
    c.ecx = c.esp + 0x20u;  // 005CA9AF lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x005CA9B8);  // 005CA9B3 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 005CA9B8 mov edx, [esp+0x18]
    c.eax = c.edi + c.edx * 1;  // 005CA9BC lea eax, [edi+edx*1]
loc_005CA9BF:
    c.eax = R32(c.eax);  // 005CA9BF mov eax, [eax]
    Push(c, c.ebp);  // 005CA9C1 push ebp
    Push(c, c.eax);  // 005CA9C2 push eax
    CallAt(c, R32(0x922688u), 0x005CA9C9);  // 005CA9C3 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 005CA9C9 add esp, 0x08
    c.ebp = 0u;  // 005CA9CC xor ebp, ebp
loc_005CA9CE:
    c.eax = R32(c.esp + 0x20u);  // 005CA9CE mov eax, [esp+0x20]
    c.esi = c.esi + 1u;  // 005CA9D2 inc esi
    c.edx = 0u;  // 005CA9D3 xor edx, edx
    c.ecx = c.esi - 0x1u;  // 005CA9D5 lea ecx, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 005CA9D8 add edi, 0x04
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 005CA9DD setl dl
    c.ecx = c.edx;  // 005CA9E0 mov ecx, edx
    if (c.ecx != c.ebp) goto loc_005CA944;  // 005CA9E4 jnz 0x005CA944
loc_005CA9EA:
    Push(c, c.ecx);  // 005CA9EA push ecx
    c.ecx = c.esp;  // 005CA9EB mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005CA9ED mov [esp+0x18], esp
    Push(c, 0x80A65Cu);  // 005CA9F1 push 0x80A65C
    CallAt(c, 0x0011EB50, 0x005CA9FB);  // 005CA9F6 call 0x0011EB50
    CallAt(c, 0x005C30F0, 0x005CAA00);  // 005CA9FB call 0x005C30F0
    c.ecx = c.esp;  // 005CAA00 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005CAA02 mov [esp+0x18], esp
    Push(c, 0x80A658u);  // 005CAA06 push 0x80A658
    CallAt(c, 0x0011EB50, 0x005CAA10);  // 005CAA0B call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005CAA15);  // 005CAA10 call 0x005BD570
    c.eax = R32(0x921EBCu);  // 005CAA15 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x878u);  // 005CAA1A mov ecx, [eax+0x878]
    c.edx = 0u;  // 005CAA20 xor edx, edx
    c.esp = c.esp + 0x4u;  // 005CAA22 add esp, 0x04
    c.esi = 0u;  // 005CAA25 xor esi, esi
    SetLow8(c.edx, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 005CAA29 setnle dl
    c.ecx = c.edx;  // 005CAA2C mov ecx, edx
    if (c.ecx == c.ebp) goto loc_005CAA8E;  // 005CAA30 jz 0x005CAA8E
loc_005CAA32:
    c.ecx = R32(c.eax + 0x878u);  // 005CAA32 mov ecx, [eax+0x878]
    ua = c.esi; ub = c.ecx;
    c.edi = c.eax + 0x870u;  // 005CAA3A lea edi, [eax+0x870]
    if (ua < ub) {  // 005CAA40 jnb 0x005CAA49
        c.ecx = R32(c.edi);  // 005CAA42 mov ecx, [edi]
        c.ecx = c.ecx + c.esi * 4;  // 005CAA44 lea ecx, [ecx+esi*4]
        goto loc_005CAA62;  // 005CAA47 jmp 0x005CAA62
    }
    c.eax = c.esi + 0x1u;  // 005CAA49 lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 005CAA4C lea edx, [eax+0x03]
    Push(c, c.edx);  // 005CAA4F push edx
    Push(c, c.eax);  // 005CAA50 push eax
    c.ecx = c.edi;  // 005CAA51 mov ecx, edi
    CallAt(c, 0x00015A90, 0x005CAA58);  // 005CAA53 call 0x00015A90
    c.eax = R32(c.edi);  // 005CAA58 mov eax, [edi]
    c.ecx = c.eax + c.esi * 4;  // 005CAA5A lea ecx, [eax+esi*4]
    c.eax = R32(0x921EBCu);  // 005CAA5D mov eax, [0x00921EBC]
loc_005CAA62:
    c.eax = R32(c.eax + 0x7F8u);  // 005CAA62 mov eax, [eax+0x7F8]
    c.ecx = R32(c.ecx);  // 005CAA68 mov ecx, [ecx]
    Push(c, c.eax);  // 005CAA6A push eax
    Push(c, c.ecx);  // 005CAA6B push ecx
    CallAt(c, R32(0x92268Cu), 0x005CAA72);  // 005CAA6C call [0x0092268C]
    c.eax = R32(0x921EBCu);  // 005CAA72 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x878u);  // 005CAA77 mov ecx, [eax+0x878]
    c.esp = c.esp + 0x8u;  // 005CAA7D add esp, 0x08
    c.edx = 0u;  // 005CAA80 xor edx, edx
    c.esi = c.esi + 1u;  // 005CAA82 inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 005CAA85 setl dl
    c.ecx = c.edx;  // 005CAA88 mov ecx, edx
    if (c.ecx != c.ebp) goto loc_005CAA32;  // 005CAA8C jnz 0x005CAA32
loc_005CAA8E:
    Push(c, 0x83AE34u);  // 005CAA8E push 0x83AE34
    c.ecx = c.esp + 0x18u;  // 005CAA93 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005CAA9C);  // 005CAA97 call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 005CAA9C lea eax, [esp+0x14]
    Push(c, c.eax);  // 005CAAA0 push eax
    Push(c, 0x3u);  // 005CAAA1 push 0x03
    W8(c.esp + 0x58u, uint8_t(0x7u));  // 005CAAA3 mov byte ptr [esp+0x58], 0x07
    CallAt(c, R32(0x9222BCu), 0x005CAAAE);  // 005CAAA8 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 005CAAAE add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 005CAAB1 lea ecx, [esp+0x14]
    W8(c.esp + 0x50u, uint8_t(0x3u));  // 005CAAB5 mov byte ptr [esp+0x50], 0x03
    CallAt(c, 0x0011D640, 0x005CAABF);  // 005CAABA call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005CAABF mov eax, [0x00921EBC]
    if (c.eax != c.ebp) {  // 005CAAC6 jz 0x005CAACD
        c.esi = c.eax + 0x4u;  // 005CAAC8 lea esi, [eax+0x04]
        goto loc_005CAACF;  // 005CAACB jmp 0x005CAACF
    }
    c.esi = 0u;  // 005CAACD xor esi, esi
loc_005CAACF:
    c.ecx = c.esp + 0x14u;  // 005CAACF lea ecx, [esp+0x14]
    Push(c, 0x808C88u);  // 005CAAD3 push 0x808C88
    Push(c, c.ecx);  // 005CAAD8 push ecx
    CallAt(c, 0x0011D890, 0x005CAADE);  // 005CAAD9 call 0x0011D890
    c.eax = R32(c.eax);  // 005CAADE mov eax, [eax]
    c.ecx = R32(c.esi);  // 005CAAE0 mov ecx, [esi]
    Push(c, c.eax);  // 005CAAE2 push eax
    Push(c, c.ecx);  // 005CAAE3 push ecx
    CallAt(c, R32(0x9221A4u), 0x005CAAEA);  // 005CAAE4 call [0x009221A4]
    c.esi = R32(0x921EBCu);  // 005CAAEA mov esi, [0x00921EBC]
    c.esp = c.esp + 0x10u;  // 005CAAF0 add esp, 0x10
    if (c.esi != c.ebp) {  // 005CAAF5 jz 0x005CAAFC
        c.esi = c.esi + 0x4u;  // 005CAAF7 add esi, 0x04
        goto loc_005CAAFE;  // 005CAAFA jmp 0x005CAAFE
    }
    c.esi = 0u;  // 005CAAFC xor esi, esi
loc_005CAAFE:
    c.edx = c.esp + 0x14u;  // 005CAAFE lea edx, [esp+0x14]
    Push(c, 0x80A63Cu);  // 005CAB02 push 0x80A63C
    Push(c, c.edx);  // 005CAB07 push edx
    CallAt(c, 0x0011D890, 0x005CAB0D);  // 005CAB08 call 0x0011D890
    c.eax = R32(c.eax);  // 005CAB0D mov eax, [eax]
    c.ecx = R32(c.esi);  // 005CAB0F mov ecx, [esi]
    Push(c, c.eax);  // 005CAB11 push eax
    Push(c, c.ecx);  // 005CAB12 push ecx
    CallAt(c, R32(0x9221A4u), 0x005CAB19);  // 005CAB13 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 005CAB19 add esp, 0x10
    Push(c, 0x80A620u);  // 005CAB1C push 0x80A620
    c.ecx = c.esp + 0x18u;  // 005CAB21 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005CAB2A);  // 005CAB25 call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005CAB2A mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x8B8u);  // 005CAB2F mov eax, [eax+0x8B8]
    Push(c, c.ebp);  // 005CAB35 push ebp
    Push(c, 0x9BCFE79Fu);  // 005CAB36 push 0x9BCFE79F
    c.ecx = c.esp + 0x1Cu;  // 005CAB3B lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005CAB3F push ecx
    Push(c, c.eax);  // 005CAB40 push eax
    W8(c.esp + 0x60u, uint8_t(0x8u));  // 005CAB41 mov byte ptr [esp+0x60], 0x08
    CallAt(c, R32(0x92220Cu), 0x005CAB4C);  // 005CAB46 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005CAB4C add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 005CAB4F lea ecx, [esp+0x14]
    W8(c.esp + 0x50u, uint8_t(0x3u));  // 005CAB53 mov byte ptr [esp+0x50], 0x03
    CallAt(c, 0x0011D640, 0x005CAB5D);  // 005CAB58 call 0x0011D640
    c.edx = R32(0x921EBCu);  // 005CAB5D mov edx, [0x00921EBC]
    c.eax = 0x9BCFE79Fu;  // 005CAB63 mov eax, 0x9BCFE79F
    Push(c, c.eax);  // 005CAB68 push eax
    Push(c, c.ecx);  // 005CAB69 push ecx
    c.ecx = R32(c.edx + 0x8B8u);  // 005CAB6A mov ecx, [edx+0x8B8]
    c.eax = c.esp;  // 005CAB70 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005CAB72 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 005CAB76 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005CAB7D);  // 005CAB78 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005CAB7D add esp, 0x08
    Push(c, 0x80A608u);  // 005CAB80 push 0x80A608
    c.ecx = c.esp + 0x18u;  // 005CAB85 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005CAB8E);  // 005CAB89 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005CAB8E mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x848u);  // 005CAB94 mov eax, [edx+0x848]
    Push(c, c.ebp);  // 005CAB9A push ebp
    Push(c, 0x9BCFE79Fu);  // 005CAB9B push 0x9BCFE79F
    c.ecx = c.esp + 0x1Cu;  // 005CABA0 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005CABA4 push ecx
    Push(c, c.eax);  // 005CABA5 push eax
    W8(c.esp + 0x60u, uint8_t(0x9u));  // 005CABA6 mov byte ptr [esp+0x60], 0x09
    CallAt(c, R32(0x92220Cu), 0x005CABB1);  // 005CABAB call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005CABB1 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 005CABB4 lea ecx, [esp+0x14]
    W8(c.esp + 0x50u, uint8_t(0x3u));  // 005CABB8 mov byte ptr [esp+0x50], 0x03
    CallAt(c, 0x0011D640, 0x005CABC2);  // 005CABBD call 0x0011D640
    c.eax = R32(c.esp + 0x30u);  // 005CABC2 mov eax, [esp+0x30]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x50u, uint8_t(0x2u));  // 005CABC8 mov byte ptr [esp+0x50], 0x02
    if (ua != ub) {  // 005CABCD jz 0x005CABD8
        Push(c, c.eax);  // 005CABCF push eax
        CallAt(c, 0x002F5E10, 0x005CABD5);  // 005CABD0 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005CABD5 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x18u);  // 005CABD8 mov eax, [esp+0x18]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x50u, uint8_t(0x0u));  // 005CABDE mov byte ptr [esp+0x50], 0x00
    if (ua != ub) {  // 005CABE3 jz 0x005CABEE
        Push(c, c.eax);  // 005CABE5 push eax
        CallAt(c, 0x002F5E10, 0x005CABEB);  // 005CABE6 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005CABEB add esp, 0x04
    }
    c.eax = R32(c.esp + 0x24u);  // 005CABEE mov eax, [esp+0x24]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 005CABF4 mov dword ptr [esp+0x50], 0xFFFFFFFF
    if (ua != ub) {  // 005CABFC jz 0x005CAC07
        Push(c, c.eax);  // 005CABFE push eax
        CallAt(c, 0x002F5E10, 0x005CAC04);  // 005CABFF call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005CAC04 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x48u);  // 005CAC07 mov ecx, [esp+0x48]
    c.edi = Pop(c);  // 005CAC0B pop edi
    c.esi = Pop(c);  // 005CAC0C pop esi
    c.ebp = Pop(c);  // 005CAC0D pop ebp
    W32(c.fs_base, c.ecx);  // 005CAC0E mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005CAC15 pop ebx
    c.esp = c.esp + 0x44u;  // 005CAC16 add esp, 0x44
    return Ret(c);  // 005CAC19 ret
}

// BroLvl_gela_Event2MgNest1_WaitTillLoop_5CA79D (005CA79D): a piece of BroLvl_gela_Event2MgNest1 (+0x9D); the texts stop event 2 drone death, npc_event02_mg_nest_1, targetname, nod_event02_mg_nest_1, trig_evnt02_kcheck210, 220, done, obj 1 - mg nest cleared, event 2 mg C neutralized, SQD_DEN_ALC_01_AllClearSa, BAN_BLO_Takethatyabasta; calls DynArray_Resize, Scr_HashName, ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, ScrArray_AppendEntityList, DynArray_ReserveInt0_PROLOGUE, BroLvl_gela_DelayedTriggerOff_Wait_5C30F0, BroLvl_gela_SetFriendlyChain, Scr_WaitTill, Scr_Free; the script interface's 0x922B90, 0x922558, 0x9221A4, 0x922220, 0x922688, 0x92268C, 0x9222BC, 0x92220C; a loop
void BroLvl_gela_Event2MgNest1_WaitTillLoop_5CA79D(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = c.ecx;  // 005CA79D lea ecx, [ecx]
loc_005CA7A0:
    c.xmm[0] = X86Xmm{};  // 005CA7A0 xorps xmm0, xmm0
    c.ebx = c.esi - 0x1u;  // 005CA7A3 lea ebx, [esi-0x01]
    ua = c.ebx; ub = c.ecx;
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 005CA7A8 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005CA7AE movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005CA7B4 movss [esp+0x44], xmm0
    if (ua < ub) {  // 005CA7BA jnb 0x005CA7C4
        c.eax = R32(c.esp + 0x24u);  // 005CA7BC mov eax, [esp+0x24]
        c.eax = c.eax + c.edi;  // 005CA7C0 add eax, edi
        goto loc_005CA7D9;  // 005CA7C2 jmp 0x005CA7D9
    }
    c.ecx = c.esi + 0x3u;  // 005CA7C4 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005CA7C7 push ecx
    Push(c, c.esi);  // 005CA7C8 push esi
    c.ecx = c.esp + 0x2Cu;  // 005CA7C9 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x005CA7D2);  // 005CA7CD call 0x00015A90
    c.edx = R32(c.esp + 0x24u);  // 005CA7D2 mov edx, [esp+0x24]
    c.eax = c.edi + c.edx * 1;  // 005CA7D6 lea eax, [edi+edx*1]
loc_005CA7D9:
    c.eax = R32(c.eax);  // 005CA7D9 mov eax, [eax]
    Push(c, c.eax);  // 005CA7DB push eax
    CallAt(c, R32(0x922B90u), 0x005CA7E2);  // 005CA7DC call [0x00922B90]
    c.eax = c.eax + 0x64u;  // 005CA7E2 add eax, 0x64
    W32(c.esp + 0x18u, c.eax);  // 005CA7E5 mov [esp+0x18], eax
    c.eax = R32(c.esp + 0x30u);  // 005CA7E9 mov eax, [esp+0x30]
    c.esp = c.esp + 0x4u;  // 005CA7ED add esp, 0x04
    if (c.ebx < c.eax) {  // 005CA7F2 jnb 0x005CA7FD
        c.ecx = R32(c.esp + 0x24u);  // 005CA7F4 mov ecx, [esp+0x24]
        c.eax = c.edi + c.ecx * 1;  // 005CA7F8 lea eax, [edi+ecx*1]
        goto loc_005CA811;  // 005CA7FB jmp 0x005CA811
    }
    c.edx = c.esi + 0x3u;  // 005CA7FD lea edx, [esi+0x03]
    Push(c, c.edx);  // 005CA800 push edx
    Push(c, c.esi);  // 005CA801 push esi
    c.ecx = c.esp + 0x2Cu;  // 005CA802 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x005CA80B);  // 005CA806 call 0x00015A90
    c.eax = R32(c.esp + 0x24u);  // 005CA80B mov eax, [esp+0x24]
    c.eax = c.eax + c.edi;  // 005CA80F add eax, edi
loc_005CA811:
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 005CA811 fild [esp+0x14]
    c.eax = R32(c.eax);  // 005CA815 mov eax, [eax]
    c.ecx = c.esp + 0x3Cu;  // 005CA817 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 005CA81B push ecx
    FstpF(c, c.esp + 0x18u);  // 005CA81C fstp [esp+0x18]
    c.edx = R32(c.esp + 0x18u);  // 005CA820 mov edx, [esp+0x18]
    Push(c, c.edx);  // 005CA824 push edx
    Push(c, c.eax);  // 005CA825 push eax
    CallAt(c, R32(0x922558u), 0x005CA82C);  // 005CA826 call [0x00922558]
    c.ecx = R32(c.esp + 0x38u);  // 005CA82C mov ecx, [esp+0x38]
    c.esp = c.esp + 0xCu;  // 005CA830 add esp, 0x0C
    c.esi = c.esi + 1u;  // 005CA833 inc esi
    c.edx = 0u;  // 005CA834 xor edx, edx
    c.eax = c.esi - 0x1u;  // 005CA836 lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 005CA839 add edi, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 005CA83E setl dl
    c.eax = c.edx;  // 005CA841 mov eax, edx
    if (c.eax != c.ebp) goto loc_005CA7A0;  // 005CA845 jnz 0x005CA7A0
    c.esi = R32(0x921EBCu);  // 005CA84B mov esi, [0x00921EBC]
    if (c.esi != c.ebp) {  // 005CA853 jz 0x005CA85A
        c.esi = c.esi + 0x4u;  // 005CA855 add esi, 0x04
        goto loc_005CA85C;  // 005CA858 jmp 0x005CA85C
    }
    c.esi = 0u;  // 005CA85A xor esi, esi
loc_005CA85C:
    c.eax = c.esp + 0x14u;  // 005CA85C lea eax, [esp+0x14]
    Push(c, 0x808F98u);  // 005CA860 push 0x808F98
    Push(c, c.eax);  // 005CA865 push eax
    CallAt(c, 0x0011D890, 0x005CA86B);  // 005CA866 call 0x0011D890
    c.eax = R32(c.eax);  // 005CA86B mov eax, [eax]
    c.ecx = R32(c.esi);  // 005CA86D mov ecx, [esi]
    Push(c, c.eax);  // 005CA86F push eax
    Push(c, c.ecx);  // 005CA870 push ecx
    CallAt(c, R32(0x9221A4u), 0x005CA877);  // 005CA871 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 005CA877 add esp, 0x10
    W32(c.esp + 0x18u, c.ebp);  // 005CA87A mov [esp+0x18], ebp
    W32(c.esp + 0x1Cu, c.ebp);  // 005CA87E mov [esp+0x1C], ebp
    W32(c.esp + 0x20u, c.ebp);  // 005CA882 mov [esp+0x20], ebp
    W32(c.esp + 0x30u, c.ebp);  // 005CA886 mov [esp+0x30], ebp
    W32(c.esp + 0x34u, c.ebp);  // 005CA88A mov [esp+0x34], ebp
    W32(c.esp + 0x38u, c.ebp);  // 005CA88E mov [esp+0x38], ebp
    Push(c, 0x80A68Cu);  // 005CA892 push 0x80A68C
    c.ecx = c.esp + 0x14u;  // 005CA897 lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0x3u));  // 005CA89B mov byte ptr [esp+0x54], 0x03
    CallAt(c, 0x0011EB50, 0x005CA8A5);  // 005CA8A0 call 0x0011EB50
    Push(c, c.ebp);  // 005CA8A5 push ebp
    c.ecx = c.esp + 0x1Cu;  // 005CA8A6 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005CA8AA push ecx
    c.eax = 0x2D36ED4Eu;  // 005CA8AB mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005CA8B0 push eax
    c.edx = c.esp + 0x1Cu;  // 005CA8B1 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005CA8B5 push edx
    W8(c.esp + 0x60u, uint8_t(0x4u));  // 005CA8B6 mov byte ptr [esp+0x60], 0x04
    CallAt(c, 0x0011F5D0, 0x005CA8C0);  // 005CA8BB call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005CA8C0 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005CA8C3 lea ecx, [esp+0x10]
    W8(c.esp + 0x50u, uint8_t(0x3u));  // 005CA8C7 mov byte ptr [esp+0x50], 0x03
    CallAt(c, 0x0011D640, 0x005CA8D1);  // 005CA8CC call 0x0011D640
    Push(c, 0x82DDA8u);  // 005CA8D1 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 005CA8D6 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005CA8DF);  // 005CA8DA call 0x0011EB50
    SetLow8(c.ebx, 0x5u);  // 005CA8DF mov bl, 0x05
    Push(c, 0x80A674u);  // 005CA8E1 push 0x80A674
    c.ecx = c.esp + 0x14u;  // 005CA8E6 lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 005CA8EA mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011EB50, 0x005CA8F3);  // 005CA8EE call 0x0011EB50
    c.eax = c.esp + 0x30u;  // 005CA8F3 lea eax, [esp+0x30]
    Push(c, c.eax);  // 005CA8F7 push eax
    c.ecx = c.esp + 0x18u;  // 005CA8F8 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005CA8FC push ecx
    c.edx = c.esp + 0x18u;  // 005CA8FD lea edx, [esp+0x18]
    Push(c, c.edx);  // 005CA901 push edx
    W8(c.esp + 0x5Cu, uint8_t(0x6u));  // 005CA902 mov byte ptr [esp+0x5C], 0x06
    CallAt(c, 0x0011F1B0, 0x005CA90C);  // 005CA907 call 0x0011F1B0
    c.esp = c.esp + 0xCu;  // 005CA90C add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 005CA90F lea ecx, [esp+0x10]
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 005CA913 mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x005CA91C);  // 005CA917 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 005CA91C lea ecx, [esp+0x14]
    W8(c.esp + 0x50u, uint8_t(0x3u));  // 005CA920 mov byte ptr [esp+0x50], 0x03
    CallAt(c, 0x0011D640, 0x005CA92A);  // 005CA925 call 0x0011D640
    c.eax = R32(c.esp + 0x20u);  // 005CA92A mov eax, [esp+0x20]
    c.ecx = 0u;  // 005CA92E xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 005CA932 setnle cl
    if (c.ecx == c.ebp) goto loc_005CA9EA;  // 005CA937 jz 0x005CA9EA
    c.edi = 0u;  // 005CA93D xor edi, edi
    c.esi = 0x1u;  // 005CA93F mov esi, 0x01
loc_005CA944:
    c.ebx = c.esi - 0x1u;  // 005CA944 lea ebx, [esi-0x01]
    if (c.ebx < c.eax) {  // 005CA949 jnb 0x005CA953
        c.eax = R32(c.esp + 0x18u);  // 005CA94B mov eax, [esp+0x18]
        c.eax = c.eax + c.edi;  // 005CA94F add eax, edi
        goto loc_005CA968;  // 005CA951 jmp 0x005CA968
    }
    c.ecx = c.esi + 0x3u;  // 005CA953 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005CA956 push ecx
    Push(c, c.esi);  // 005CA957 push esi
    c.ecx = c.esp + 0x20u;  // 005CA958 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x005CA961);  // 005CA95C call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 005CA961 mov edx, [esp+0x18]
    c.eax = c.edi + c.edx * 1;  // 005CA965 lea eax, [edi+edx*1]
loc_005CA968:
    c.eax = R32(c.eax);  // 005CA968 mov eax, [eax]
    Push(c, c.eax);  // 005CA96A push eax
    CallAt(c, R32(0x922220u), 0x005CA971);  // 005CA96B call [0x00922220]
    c.esp = c.esp + 0x4u;  // 005CA971 add esp, 0x04
    if (c.eax == 0) goto loc_005CA9CE;  // 005CA976 jz 0x005CA9CE
    if (c.ebx < R32(c.esp + 0x38u)) {  // 005CA97C jnb 0x005CA987
        c.eax = R32(c.esp + 0x30u);  // 005CA97E mov eax, [esp+0x30]
        c.ebp = c.edi + c.eax * 1;  // 005CA982 lea ebp, [edi+eax*1]
        goto loc_005CA99C;  // 005CA985 jmp 0x005CA99C
    }
    c.ecx = c.esi + 0x3u;  // 005CA987 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005CA98A push ecx
    Push(c, c.esi);  // 005CA98B push esi
    c.ecx = c.esp + 0x38u;  // 005CA98C lea ecx, [esp+0x38]
    CallAt(c, 0x0045D480, 0x005CA995);  // 005CA990 call 0x0045D480
    c.edx = R32(c.esp + 0x30u);  // 005CA995 mov edx, [esp+0x30]
    c.ebp = c.edi + c.edx * 1;  // 005CA999 lea ebp, [edi+edx*1]
loc_005CA99C:
    if (c.ebx < R32(c.esp + 0x20u)) {  // 005CA9A0 jnb 0x005CA9AA
        c.eax = R32(c.esp + 0x18u);  // 005CA9A2 mov eax, [esp+0x18]
        c.eax = c.eax + c.edi;  // 005CA9A6 add eax, edi
        goto loc_005CA9BF;  // 005CA9A8 jmp 0x005CA9BF
    }
    c.ecx = c.esi + 0x3u;  // 005CA9AA lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005CA9AD push ecx
    Push(c, c.esi);  // 005CA9AE push esi
    c.ecx = c.esp + 0x20u;  // 005CA9AF lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x005CA9B8);  // 005CA9B3 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 005CA9B8 mov edx, [esp+0x18]
    c.eax = c.edi + c.edx * 1;  // 005CA9BC lea eax, [edi+edx*1]
loc_005CA9BF:
    c.eax = R32(c.eax);  // 005CA9BF mov eax, [eax]
    Push(c, c.ebp);  // 005CA9C1 push ebp
    Push(c, c.eax);  // 005CA9C2 push eax
    CallAt(c, R32(0x922688u), 0x005CA9C9);  // 005CA9C3 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 005CA9C9 add esp, 0x08
    c.ebp = 0u;  // 005CA9CC xor ebp, ebp
loc_005CA9CE:
    c.eax = R32(c.esp + 0x20u);  // 005CA9CE mov eax, [esp+0x20]
    c.esi = c.esi + 1u;  // 005CA9D2 inc esi
    c.edx = 0u;  // 005CA9D3 xor edx, edx
    c.ecx = c.esi - 0x1u;  // 005CA9D5 lea ecx, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 005CA9D8 add edi, 0x04
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 005CA9DD setl dl
    c.ecx = c.edx;  // 005CA9E0 mov ecx, edx
    if (c.ecx != c.ebp) goto loc_005CA944;  // 005CA9E4 jnz 0x005CA944
loc_005CA9EA:
    Push(c, c.ecx);  // 005CA9EA push ecx
    c.ecx = c.esp;  // 005CA9EB mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005CA9ED mov [esp+0x18], esp
    Push(c, 0x80A65Cu);  // 005CA9F1 push 0x80A65C
    CallAt(c, 0x0011EB50, 0x005CA9FB);  // 005CA9F6 call 0x0011EB50
    CallAt(c, 0x005C30F0, 0x005CAA00);  // 005CA9FB call 0x005C30F0
    c.ecx = c.esp;  // 005CAA00 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005CAA02 mov [esp+0x18], esp
    Push(c, 0x80A658u);  // 005CAA06 push 0x80A658
    CallAt(c, 0x0011EB50, 0x005CAA10);  // 005CAA0B call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005CAA15);  // 005CAA10 call 0x005BD570
    c.eax = R32(0x921EBCu);  // 005CAA15 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x878u);  // 005CAA1A mov ecx, [eax+0x878]
    c.edx = 0u;  // 005CAA20 xor edx, edx
    c.esp = c.esp + 0x4u;  // 005CAA22 add esp, 0x04
    c.esi = 0u;  // 005CAA25 xor esi, esi
    SetLow8(c.edx, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 005CAA29 setnle dl
    c.ecx = c.edx;  // 005CAA2C mov ecx, edx
    if (c.ecx == c.ebp) goto loc_005CAA8E;  // 005CAA30 jz 0x005CAA8E
loc_005CAA32:
    c.ecx = R32(c.eax + 0x878u);  // 005CAA32 mov ecx, [eax+0x878]
    ua = c.esi; ub = c.ecx;
    c.edi = c.eax + 0x870u;  // 005CAA3A lea edi, [eax+0x870]
    if (ua < ub) {  // 005CAA40 jnb 0x005CAA49
        c.ecx = R32(c.edi);  // 005CAA42 mov ecx, [edi]
        c.ecx = c.ecx + c.esi * 4;  // 005CAA44 lea ecx, [ecx+esi*4]
        goto loc_005CAA62;  // 005CAA47 jmp 0x005CAA62
    }
    c.eax = c.esi + 0x1u;  // 005CAA49 lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 005CAA4C lea edx, [eax+0x03]
    Push(c, c.edx);  // 005CAA4F push edx
    Push(c, c.eax);  // 005CAA50 push eax
    c.ecx = c.edi;  // 005CAA51 mov ecx, edi
    CallAt(c, 0x00015A90, 0x005CAA58);  // 005CAA53 call 0x00015A90
    c.eax = R32(c.edi);  // 005CAA58 mov eax, [edi]
    c.ecx = c.eax + c.esi * 4;  // 005CAA5A lea ecx, [eax+esi*4]
    c.eax = R32(0x921EBCu);  // 005CAA5D mov eax, [0x00921EBC]
loc_005CAA62:
    c.eax = R32(c.eax + 0x7F8u);  // 005CAA62 mov eax, [eax+0x7F8]
    c.ecx = R32(c.ecx);  // 005CAA68 mov ecx, [ecx]
    Push(c, c.eax);  // 005CAA6A push eax
    Push(c, c.ecx);  // 005CAA6B push ecx
    CallAt(c, R32(0x92268Cu), 0x005CAA72);  // 005CAA6C call [0x0092268C]
    c.eax = R32(0x921EBCu);  // 005CAA72 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x878u);  // 005CAA77 mov ecx, [eax+0x878]
    c.esp = c.esp + 0x8u;  // 005CAA7D add esp, 0x08
    c.edx = 0u;  // 005CAA80 xor edx, edx
    c.esi = c.esi + 1u;  // 005CAA82 inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 005CAA85 setl dl
    c.ecx = c.edx;  // 005CAA88 mov ecx, edx
    if (c.ecx != c.ebp) goto loc_005CAA32;  // 005CAA8C jnz 0x005CAA32
loc_005CAA8E:
    Push(c, 0x83AE34u);  // 005CAA8E push 0x83AE34
    c.ecx = c.esp + 0x18u;  // 005CAA93 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005CAA9C);  // 005CAA97 call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 005CAA9C lea eax, [esp+0x14]
    Push(c, c.eax);  // 005CAAA0 push eax
    Push(c, 0x3u);  // 005CAAA1 push 0x03
    W8(c.esp + 0x58u, uint8_t(0x7u));  // 005CAAA3 mov byte ptr [esp+0x58], 0x07
    CallAt(c, R32(0x9222BCu), 0x005CAAAE);  // 005CAAA8 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 005CAAAE add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 005CAAB1 lea ecx, [esp+0x14]
    W8(c.esp + 0x50u, uint8_t(0x3u));  // 005CAAB5 mov byte ptr [esp+0x50], 0x03
    CallAt(c, 0x0011D640, 0x005CAABF);  // 005CAABA call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005CAABF mov eax, [0x00921EBC]
    if (c.eax != c.ebp) {  // 005CAAC6 jz 0x005CAACD
        c.esi = c.eax + 0x4u;  // 005CAAC8 lea esi, [eax+0x04]
        goto loc_005CAACF;  // 005CAACB jmp 0x005CAACF
    }
    c.esi = 0u;  // 005CAACD xor esi, esi
loc_005CAACF:
    c.ecx = c.esp + 0x14u;  // 005CAACF lea ecx, [esp+0x14]
    Push(c, 0x808C88u);  // 005CAAD3 push 0x808C88
    Push(c, c.ecx);  // 005CAAD8 push ecx
    CallAt(c, 0x0011D890, 0x005CAADE);  // 005CAAD9 call 0x0011D890
    c.eax = R32(c.eax);  // 005CAADE mov eax, [eax]
    c.ecx = R32(c.esi);  // 005CAAE0 mov ecx, [esi]
    Push(c, c.eax);  // 005CAAE2 push eax
    Push(c, c.ecx);  // 005CAAE3 push ecx
    CallAt(c, R32(0x9221A4u), 0x005CAAEA);  // 005CAAE4 call [0x009221A4]
    c.esi = R32(0x921EBCu);  // 005CAAEA mov esi, [0x00921EBC]
    c.esp = c.esp + 0x10u;  // 005CAAF0 add esp, 0x10
    if (c.esi != c.ebp) {  // 005CAAF5 jz 0x005CAAFC
        c.esi = c.esi + 0x4u;  // 005CAAF7 add esi, 0x04
        goto loc_005CAAFE;  // 005CAAFA jmp 0x005CAAFE
    }
    c.esi = 0u;  // 005CAAFC xor esi, esi
loc_005CAAFE:
    c.edx = c.esp + 0x14u;  // 005CAAFE lea edx, [esp+0x14]
    Push(c, 0x80A63Cu);  // 005CAB02 push 0x80A63C
    Push(c, c.edx);  // 005CAB07 push edx
    CallAt(c, 0x0011D890, 0x005CAB0D);  // 005CAB08 call 0x0011D890
    c.eax = R32(c.eax);  // 005CAB0D mov eax, [eax]
    c.ecx = R32(c.esi);  // 005CAB0F mov ecx, [esi]
    Push(c, c.eax);  // 005CAB11 push eax
    Push(c, c.ecx);  // 005CAB12 push ecx
    CallAt(c, R32(0x9221A4u), 0x005CAB19);  // 005CAB13 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 005CAB19 add esp, 0x10
    Push(c, 0x80A620u);  // 005CAB1C push 0x80A620
    c.ecx = c.esp + 0x18u;  // 005CAB21 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005CAB2A);  // 005CAB25 call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005CAB2A mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x8B8u);  // 005CAB2F mov eax, [eax+0x8B8]
    Push(c, c.ebp);  // 005CAB35 push ebp
    Push(c, 0x9BCFE79Fu);  // 005CAB36 push 0x9BCFE79F
    c.ecx = c.esp + 0x1Cu;  // 005CAB3B lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005CAB3F push ecx
    Push(c, c.eax);  // 005CAB40 push eax
    W8(c.esp + 0x60u, uint8_t(0x8u));  // 005CAB41 mov byte ptr [esp+0x60], 0x08
    CallAt(c, R32(0x92220Cu), 0x005CAB4C);  // 005CAB46 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005CAB4C add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 005CAB4F lea ecx, [esp+0x14]
    W8(c.esp + 0x50u, uint8_t(0x3u));  // 005CAB53 mov byte ptr [esp+0x50], 0x03
    CallAt(c, 0x0011D640, 0x005CAB5D);  // 005CAB58 call 0x0011D640
    c.edx = R32(0x921EBCu);  // 005CAB5D mov edx, [0x00921EBC]
    c.eax = 0x9BCFE79Fu;  // 005CAB63 mov eax, 0x9BCFE79F
    Push(c, c.eax);  // 005CAB68 push eax
    Push(c, c.ecx);  // 005CAB69 push ecx
    c.ecx = R32(c.edx + 0x8B8u);  // 005CAB6A mov ecx, [edx+0x8B8]
    c.eax = c.esp;  // 005CAB70 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005CAB72 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 005CAB76 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005CAB7D);  // 005CAB78 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005CAB7D add esp, 0x08
    Push(c, 0x80A608u);  // 005CAB80 push 0x80A608
    c.ecx = c.esp + 0x18u;  // 005CAB85 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005CAB8E);  // 005CAB89 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005CAB8E mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x848u);  // 005CAB94 mov eax, [edx+0x848]
    Push(c, c.ebp);  // 005CAB9A push ebp
    Push(c, 0x9BCFE79Fu);  // 005CAB9B push 0x9BCFE79F
    c.ecx = c.esp + 0x1Cu;  // 005CABA0 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005CABA4 push ecx
    Push(c, c.eax);  // 005CABA5 push eax
    W8(c.esp + 0x60u, uint8_t(0x9u));  // 005CABA6 mov byte ptr [esp+0x60], 0x09
    CallAt(c, R32(0x92220Cu), 0x005CABB1);  // 005CABAB call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005CABB1 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 005CABB4 lea ecx, [esp+0x14]
    W8(c.esp + 0x50u, uint8_t(0x3u));  // 005CABB8 mov byte ptr [esp+0x50], 0x03
    CallAt(c, 0x0011D640, 0x005CABC2);  // 005CABBD call 0x0011D640
    c.eax = R32(c.esp + 0x30u);  // 005CABC2 mov eax, [esp+0x30]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x50u, uint8_t(0x2u));  // 005CABC8 mov byte ptr [esp+0x50], 0x02
    if (ua != ub) {  // 005CABCD jz 0x005CABD8
        Push(c, c.eax);  // 005CABCF push eax
        CallAt(c, 0x002F5E10, 0x005CABD5);  // 005CABD0 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005CABD5 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x18u);  // 005CABD8 mov eax, [esp+0x18]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x50u, uint8_t(0x0u));  // 005CABDE mov byte ptr [esp+0x50], 0x00
    if (ua != ub) {  // 005CABE3 jz 0x005CABEE
        Push(c, c.eax);  // 005CABE5 push eax
        CallAt(c, 0x002F5E10, 0x005CABEB);  // 005CABE6 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005CABEB add esp, 0x04
    }
    c.eax = R32(c.esp + 0x24u);  // 005CABEE mov eax, [esp+0x24]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 005CABF4 mov dword ptr [esp+0x50], 0xFFFFFFFF
    if (ua != ub) {  // 005CABFC jz 0x005CAC07
        Push(c, c.eax);  // 005CABFE push eax
        CallAt(c, 0x002F5E10, 0x005CAC04);  // 005CABFF call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005CAC04 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x48u);  // 005CAC07 mov ecx, [esp+0x48]
    c.edi = Pop(c);  // 005CAC0B pop edi
    c.esi = Pop(c);  // 005CAC0C pop esi
    c.ebp = Pop(c);  // 005CAC0D pop ebp
    W32(c.fs_base, c.ecx);  // 005CAC0E mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005CAC15 pop ebx
    c.esp = c.esp + 0x44u;  // 005CAC16 add esp, 0x44
    return Ret(c);  // 005CAC19 ret
}

// BroLvl_gela_Event2MgNest2_WaitTillLoop_5CAC20 (005CAC20): the texts trig_evnt02_mg_nest_2, 220, BAN_DEN_KEL_Icoulduses, event 2 mg C neutralized, npc_event02_mg_nest_2, targetname, nod_event02_mg_nest_2, trig_evnt02_kcheck220, done, obj 1 - mg nest cleared, 230, SQD_HAW_ALC_05_ClearUp, BAN_BLO_DEN_HaDidjasee, BAN_DEN_BLO_Nevermissa; calls ScriptString_FromText, BroLvl_gela_WaitTriggerOff, BroLvl_gela_SetFriendlyChain, DynArray_Resize, ScriptString_Release, Scr_HashName, Scr_GetArgStrings, ScrArray_AppendEntityList, DynArray_ReserveInt0_PROLOGUE, BroLvl_gela_DelayedTriggerOff_Wait_5C30F0, Scr_WaitTill, Scr_Free; the script interface's 0x92268C, 0x92220C, 0x9221A4, 0x922220, 0x922688, 0x9222BC; a loop; an SEH frame
void BroLvl_gela_Event2MgNest2_WaitTillLoop_5CAC20(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005CAC20 push 0xFFFFFFFF
    Push(c, 0x34FD69u);  // 005CAC22 push 0x34FD69
    c.eax = R32(c.fs_base);  // 005CAC27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005CAC2D push eax
    W32(c.fs_base, c.esp);  // 005CAC2E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 005CAC35 sub esp, 0x20
    Push(c, c.ebx);  // 005CAC38 push ebx
    Push(c, c.ebp);  // 005CAC39 push ebp
    Push(c, c.esi);  // 005CAC3A push esi
    Push(c, c.edi);  // 005CAC3B push edi
    Push(c, c.ecx);  // 005CAC3C push ecx
    c.ecx = c.esp;  // 005CAC3D mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005CAC3F mov [esp+0x14], esp
    Push(c, 0x80A780u);  // 005CAC43 push 0x80A780
    CallAt(c, 0x0011EB50, 0x005CAC4D);  // 005CAC48 call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005CAC52);  // 005CAC4D call 0x005BD600
    c.ecx = c.esp;  // 005CAC52 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005CAC54 mov [esp+0x14], esp
    Push(c, 0x80A658u);  // 005CAC58 push 0x80A658
    CallAt(c, 0x0011EB50, 0x005CAC62);  // 005CAC5D call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005CAC67);  // 005CAC62 call 0x005BD570
    c.eax = R32(0x921EBCu);  // 005CAC67 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x878u);  // 005CAC6C mov ecx, [eax+0x878]
    c.edx = 0u;  // 005CAC72 xor edx, edx
    c.ebp = 0u;  // 005CAC74 xor ebp, ebp
    c.esp = c.esp + 0x4u;  // 005CAC76 add esp, 0x04
    c.esi = 0u;  // 005CAC79 xor esi, esi
    SetLow8(c.edx, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 005CAC7D setnle dl
    c.ecx = c.edx;  // 005CAC80 mov ecx, edx
    if (c.ecx == c.ebp) goto loc_005CACEC;  // 005CAC84 jz 0x005CACEC
    goto loc_005CAC90;  // 005CAC86 jmp 0x005CAC90
loc_005CAC90:
    c.ecx = R32(c.eax + 0x878u);  // 005CAC90 mov ecx, [eax+0x878]
    ua = c.esi; ub = c.ecx;
    c.edi = c.eax + 0x870u;  // 005CAC98 lea edi, [eax+0x870]
    if (ua < ub) {  // 005CAC9E jnb 0x005CACA7
        c.ecx = R32(c.edi);  // 005CACA0 mov ecx, [edi]
        c.ecx = c.ecx + c.esi * 4;  // 005CACA2 lea ecx, [ecx+esi*4]
        goto loc_005CACC0;  // 005CACA5 jmp 0x005CACC0
    }
    c.eax = c.esi + 0x1u;  // 005CACA7 lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 005CACAA lea edx, [eax+0x03]
    Push(c, c.edx);  // 005CACAD push edx
    Push(c, c.eax);  // 005CACAE push eax
    c.ecx = c.edi;  // 005CACAF mov ecx, edi
    CallAt(c, 0x00015A90, 0x005CACB6);  // 005CACB1 call 0x00015A90
    c.eax = R32(c.edi);  // 005CACB6 mov eax, [edi]
    c.ecx = c.eax + c.esi * 4;  // 005CACB8 lea ecx, [eax+esi*4]
    c.eax = R32(0x921EBCu);  // 005CACBB mov eax, [0x00921EBC]
loc_005CACC0:
    c.eax = R32(c.eax + 0x7F8u);  // 005CACC0 mov eax, [eax+0x7F8]
    c.ecx = R32(c.ecx);  // 005CACC6 mov ecx, [ecx]
    Push(c, c.eax);  // 005CACC8 push eax
    Push(c, c.ecx);  // 005CACC9 push ecx
    CallAt(c, R32(0x92268Cu), 0x005CACD0);  // 005CACCA call [0x0092268C]
    c.eax = R32(0x921EBCu);  // 005CACD0 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x878u);  // 005CACD5 mov ecx, [eax+0x878]
    c.esp = c.esp + 0x8u;  // 005CACDB add esp, 0x08
    c.edx = 0u;  // 005CACDE xor edx, edx
    c.esi = c.esi + 1u;  // 005CACE0 inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 005CACE3 setl dl
    c.ecx = c.edx;  // 005CACE6 mov ecx, edx
    if (c.ecx != c.ebp) goto loc_005CAC90;  // 005CACEA jnz 0x005CAC90
loc_005CACEC:
    Push(c, 0x80A768u);  // 005CACEC push 0x80A768
    c.ecx = c.esp + 0x14u;  // 005CACF1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CACFA);  // 005CACF5 call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005CACFA mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x8B8u);  // 005CACFF mov eax, [eax+0x8B8]
    Push(c, c.ebp);  // 005CAD05 push ebp
    Push(c, 0x9BCFE79Fu);  // 005CAD06 push 0x9BCFE79F
    c.ecx = c.esp + 0x18u;  // 005CAD0B lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005CAD0F push ecx
    Push(c, c.eax);  // 005CAD10 push eax
    W32(c.esp + 0x48u, c.ebp);  // 005CAD11 mov [esp+0x48], ebp
    CallAt(c, R32(0x92220Cu), 0x005CAD1B);  // 005CAD15 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005CAD1B add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005CAD1E lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 005CAD22 mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005CAD2F);  // 005CAD2A call 0x0011D640
    c.esi = R32(0x921EBCu);  // 005CAD2F mov esi, [0x00921EBC]
    if (c.esi != c.ebp) {  // 005CAD37 jz 0x005CAD3E
        c.esi = c.esi + 0x4u;  // 005CAD39 add esi, 0x04
        goto loc_005CAD40;  // 005CAD3C jmp 0x005CAD40
    }
    c.esi = 0u;  // 005CAD3E xor esi, esi
loc_005CAD40:
    c.edx = c.esp + 0x10u;  // 005CAD40 lea edx, [esp+0x10]
    Push(c, 0x80A63Cu);  // 005CAD44 push 0x80A63C
    Push(c, c.edx);  // 005CAD49 push edx
    CallAt(c, 0x0011D890, 0x005CAD4F);  // 005CAD4A call 0x0011D890
    c.eax = R32(c.eax);  // 005CAD4F mov eax, [eax]
    c.ecx = R32(c.esi);  // 005CAD51 mov ecx, [esi]
    Push(c, c.eax);  // 005CAD53 push eax
    Push(c, c.ecx);  // 005CAD54 push ecx
    CallAt(c, R32(0x9221A4u), 0x005CAD5B);  // 005CAD55 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 005CAD5B add esp, 0x10
    W32(c.esp + 0x18u, c.ebp);  // 005CAD5E mov [esp+0x18], ebp
    W32(c.esp + 0x1Cu, c.ebp);  // 005CAD62 mov [esp+0x1C], ebp
    W32(c.esp + 0x20u, c.ebp);  // 005CAD66 mov [esp+0x20], ebp
    c.esi = 0x1u;  // 005CAD6A mov esi, 0x01
    W32(c.esp + 0x38u, c.esi);  // 005CAD6F mov [esp+0x38], esi
    W32(c.esp + 0x24u, c.ebp);  // 005CAD73 mov [esp+0x24], ebp
    W32(c.esp + 0x28u, c.ebp);  // 005CAD77 mov [esp+0x28], ebp
    W32(c.esp + 0x2Cu, c.ebp);  // 005CAD7B mov [esp+0x2C], ebp
    SetLow8(c.ebx, 0x2u);  // 005CAD7F mov bl, 0x02
    Push(c, 0x80A750u);  // 005CAD81 push 0x80A750
    c.ecx = c.esp + 0x14u;  // 005CAD86 lea ecx, [esp+0x14]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 005CAD8A mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011EB50, 0x005CAD93);  // 005CAD8E call 0x0011EB50
    Push(c, c.ebp);  // 005CAD93 push ebp
    c.ecx = c.esp + 0x1Cu;  // 005CAD94 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005CAD98 push ecx
    c.eax = 0x2D36ED4Eu;  // 005CAD99 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005CAD9E push eax
    c.edx = c.esp + 0x1Cu;  // 005CAD9F lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005CADA3 push edx
    W8(c.esp + 0x48u, uint8_t(0x3u));  // 005CADA4 mov byte ptr [esp+0x48], 0x03
    CallAt(c, 0x0011F5D0, 0x005CADAE);  // 005CADA9 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005CADAE add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005CADB1 lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 005CADB5 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x005CADBE);  // 005CADB9 call 0x0011D640
    Push(c, 0x82DDA8u);  // 005CADBE push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 005CADC3 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005CADCC);  // 005CADC7 call 0x0011EB50
    Push(c, 0x80A738u);  // 005CADCC push 0x80A738
    c.ecx = c.esp + 0x14u;  // 005CADD1 lea ecx, [esp+0x14]
    W8(c.esp + 0x3Cu, uint8_t(0x4u));  // 005CADD5 mov byte ptr [esp+0x3C], 0x04
    CallAt(c, 0x0011EB50, 0x005CADDF);  // 005CADDA call 0x0011EB50
    c.eax = c.esp + 0x24u;  // 005CADDF lea eax, [esp+0x24]
    Push(c, c.eax);  // 005CADE3 push eax
    c.ecx = c.esp + 0x18u;  // 005CADE4 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005CADE8 push ecx
    c.edx = c.esp + 0x18u;  // 005CADE9 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005CADED push edx
    W8(c.esp + 0x44u, uint8_t(0x5u));  // 005CADEE mov byte ptr [esp+0x44], 0x05
    CallAt(c, 0x0011F1B0, 0x005CADF8);  // 005CADF3 call 0x0011F1B0
    c.esp = c.esp + 0xCu;  // 005CADF8 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 005CADFB lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t(0x4u));  // 005CADFF mov byte ptr [esp+0x38], 0x04
    CallAt(c, 0x0011D640, 0x005CAE09);  // 005CAE04 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 005CAE09 lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 005CAE0D mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x005CAE16);  // 005CAE11 call 0x0011D640
    c.eax = R32(c.esp + 0x20u);  // 005CAE16 mov eax, [esp+0x20]
    c.ecx = 0u;  // 005CAE1A xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 005CAE1E setnle cl
    if (c.ecx == c.ebp) goto loc_005CAEE0;  // 005CAE23 jz 0x005CAEE0
    c.edi = 0u;  // 005CAE29 xor edi, edi
    goto loc_005CAE30;  // 005CAE2B jmp 0x005CAE30
loc_005CAE30:
    c.ecx = c.esi - 0x1u;  // 005CAE30 lea ecx, [esi-0x01]
    if (c.ecx < c.eax) {  // 005CAE35 jnb 0x005CAE3F
        c.eax = R32(c.esp + 0x18u);  // 005CAE37 mov eax, [esp+0x18]
        c.eax = c.eax + c.edi;  // 005CAE3B add eax, edi
        goto loc_005CAE54;  // 005CAE3D jmp 0x005CAE54
    }
    c.ecx = c.esi + 0x3u;  // 005CAE3F lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005CAE42 push ecx
    Push(c, c.esi);  // 005CAE43 push esi
    c.ecx = c.esp + 0x20u;  // 005CAE44 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x005CAE4D);  // 005CAE48 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 005CAE4D mov edx, [esp+0x18]
    c.eax = c.edi + c.edx * 1;  // 005CAE51 lea eax, [edi+edx*1]
loc_005CAE54:
    c.eax = R32(c.eax);  // 005CAE54 mov eax, [eax]
    Push(c, c.eax);  // 005CAE56 push eax
    CallAt(c, R32(0x922220u), 0x005CAE5D);  // 005CAE57 call [0x00922220]
    c.esp = c.esp + 0x4u;  // 005CAE5D add esp, 0x04
    if (c.eax == 0) goto loc_005CAEC4;  // 005CAE62 jz 0x005CAEC4
    c.ecx = R32(c.esp + 0x2Cu);  // 005CAE64 mov ecx, [esp+0x2C]
    c.eax = c.esi - 0x1u;  // 005CAE68 lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 005CAE6D jnb 0x005CAE78
        c.eax = R32(c.esp + 0x24u);  // 005CAE6F mov eax, [esp+0x24]
        c.ebp = c.edi + c.eax * 1;  // 005CAE73 lea ebp, [edi+eax*1]
        goto loc_005CAE8D;  // 005CAE76 jmp 0x005CAE8D
    }
    c.ecx = c.esi + 0x3u;  // 005CAE78 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005CAE7B push ecx
    Push(c, c.esi);  // 005CAE7C push esi
    c.ecx = c.esp + 0x2Cu;  // 005CAE7D lea ecx, [esp+0x2C]
    CallAt(c, 0x0045D480, 0x005CAE86);  // 005CAE81 call 0x0045D480
    c.edx = R32(c.esp + 0x24u);  // 005CAE86 mov edx, [esp+0x24]
    c.ebp = c.edi + c.edx * 1;  // 005CAE8A lea ebp, [edi+edx*1]
loc_005CAE8D:
    c.ecx = R32(c.esp + 0x20u);  // 005CAE8D mov ecx, [esp+0x20]
    c.eax = c.esi - 0x1u;  // 005CAE91 lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 005CAE96 jnb 0x005CAEA0
        c.eax = R32(c.esp + 0x18u);  // 005CAE98 mov eax, [esp+0x18]
        c.eax = c.eax + c.edi;  // 005CAE9C add eax, edi
        goto loc_005CAEB5;  // 005CAE9E jmp 0x005CAEB5
    }
    c.ecx = c.esi + 0x3u;  // 005CAEA0 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005CAEA3 push ecx
    Push(c, c.esi);  // 005CAEA4 push esi
    c.ecx = c.esp + 0x20u;  // 005CAEA5 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x005CAEAE);  // 005CAEA9 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 005CAEAE mov edx, [esp+0x18]
    c.eax = c.edi + c.edx * 1;  // 005CAEB2 lea eax, [edi+edx*1]
loc_005CAEB5:
    c.eax = R32(c.eax);  // 005CAEB5 mov eax, [eax]
    Push(c, c.ebp);  // 005CAEB7 push ebp
    Push(c, c.eax);  // 005CAEB8 push eax
    CallAt(c, R32(0x922688u), 0x005CAEBF);  // 005CAEB9 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 005CAEBF add esp, 0x08
    c.ebp = 0u;  // 005CAEC2 xor ebp, ebp
loc_005CAEC4:
    c.eax = R32(c.esp + 0x20u);  // 005CAEC4 mov eax, [esp+0x20]
    c.esi = c.esi + 1u;  // 005CAEC8 inc esi
    c.edx = 0u;  // 005CAEC9 xor edx, edx
    c.ecx = c.esi - 0x1u;  // 005CAECB lea ecx, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 005CAECE add edi, 0x04
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 005CAED3 setl dl
    c.ecx = c.edx;  // 005CAED6 mov ecx, edx
    if (c.ecx != c.ebp) goto loc_005CAE30;  // 005CAEDA jnz 0x005CAE30
loc_005CAEE0:
    Push(c, c.ecx);  // 005CAEE0 push ecx
    c.ecx = c.esp;  // 005CAEE1 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005CAEE3 mov [esp+0x18], esp
    Push(c, 0x80A720u);  // 005CAEE7 push 0x80A720
    CallAt(c, 0x0011EB50, 0x005CAEF1);  // 005CAEEC call 0x0011EB50
    CallAt(c, 0x005C30F0, 0x005CAEF6);  // 005CAEF1 call 0x005C30F0
    c.esp = c.esp + 0x4u;  // 005CAEF6 add esp, 0x04
    Push(c, 0x83AE34u);  // 005CAEF9 push 0x83AE34
    c.ecx = c.esp + 0x18u;  // 005CAEFE lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005CAF07);  // 005CAF02 call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 005CAF07 lea eax, [esp+0x14]
    Push(c, c.eax);  // 005CAF0B push eax
    Push(c, 0x4u);  // 005CAF0C push 0x04
    W8(c.esp + 0x40u, uint8_t(0x6u));  // 005CAF0E mov byte ptr [esp+0x40], 0x06
    CallAt(c, R32(0x9222BCu), 0x005CAF19);  // 005CAF13 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 005CAF19 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 005CAF1C lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 005CAF20 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x005CAF29);  // 005CAF24 call 0x0011D640
    c.esi = R32(0x921EBCu);  // 005CAF29 mov esi, [0x00921EBC]
    if (c.esi != c.ebp) {  // 005CAF31 jz 0x005CAF38
        c.esi = c.esi + 0x4u;  // 005CAF33 add esi, 0x04
        goto loc_005CAF3A;  // 005CAF36 jmp 0x005CAF3A
    }
    c.esi = 0u;  // 005CAF38 xor esi, esi
loc_005CAF3A:
    c.ecx = c.esp + 0x14u;  // 005CAF3A lea ecx, [esp+0x14]
    Push(c, 0x808C88u);  // 005CAF3E push 0x808C88
    Push(c, c.ecx);  // 005CAF43 push ecx
    CallAt(c, 0x0011D890, 0x005CAF49);  // 005CAF44 call 0x0011D890
    c.eax = R32(c.eax);  // 005CAF49 mov eax, [eax]
    c.ecx = R32(c.esi);  // 005CAF4B mov ecx, [esi]
    Push(c, c.eax);  // 005CAF4D push eax
    Push(c, c.ecx);  // 005CAF4E push ecx
    CallAt(c, R32(0x9221A4u), 0x005CAF55);  // 005CAF4F call [0x009221A4]
    c.esp = c.esp + 0xCu;  // 005CAF55 add esp, 0x0C
    c.ecx = c.esp;  // 005CAF58 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005CAF5A mov [esp+0x18], esp
    Push(c, 0x834B14u);  // 005CAF5E push 0x834B14
    CallAt(c, 0x0011EB50, 0x005CAF68);  // 005CAF63 call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005CAF6D);  // 005CAF68 call 0x005BD570
    c.esp = c.esp + 0x4u;  // 005CAF6D add esp, 0x04
    Push(c, 0x80A708u);  // 005CAF70 push 0x80A708
    c.ecx = c.esp + 0x18u;  // 005CAF75 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005CAF7E);  // 005CAF79 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005CAF7E mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x864u);  // 005CAF84 mov eax, [edx+0x864]
    Push(c, c.ebp);  // 005CAF8A push ebp
    Push(c, 0x9BCFE79Fu);  // 005CAF8B push 0x9BCFE79F
    c.ecx = c.esp + 0x1Cu;  // 005CAF90 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005CAF94 push ecx
    Push(c, c.eax);  // 005CAF95 push eax
    W8(c.esp + 0x48u, uint8_t(0x7u));  // 005CAF96 mov byte ptr [esp+0x48], 0x07
    CallAt(c, R32(0x92220Cu), 0x005CAFA1);  // 005CAF9B call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005CAFA1 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 005CAFA4 lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 005CAFA8 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x005CAFB1);  // 005CAFAC call 0x0011D640
    c.edx = R32(0x921EBCu);  // 005CAFB1 mov edx, [0x00921EBC]
    c.eax = 0x9BCFE79Fu;  // 005CAFB7 mov eax, 0x9BCFE79F
    Push(c, c.eax);  // 005CAFBC push eax
    Push(c, c.ecx);  // 005CAFBD push ecx
    c.ecx = R32(c.edx + 0x864u);  // 005CAFBE mov ecx, [edx+0x864]
    c.eax = c.esp;  // 005CAFC4 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005CAFC6 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 005CAFCA mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005CAFD1);  // 005CAFCC call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005CAFD1 add esp, 0x08
    Push(c, 0x80A6F0u);  // 005CAFD4 push 0x80A6F0
    c.ecx = c.esp + 0x18u;  // 005CAFD9 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005CAFE2);  // 005CAFDD call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005CAFE2 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x848u);  // 005CAFE8 mov eax, [edx+0x848]
    Push(c, c.ebp);  // 005CAFEE push ebp
    Push(c, 0x9BCFE79Fu);  // 005CAFEF push 0x9BCFE79F
    c.ecx = c.esp + 0x1Cu;  // 005CAFF4 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005CAFF8 push ecx
    Push(c, c.eax);  // 005CAFF9 push eax
    W8(c.esp + 0x48u, uint8_t(0x8u));  // 005CAFFA mov byte ptr [esp+0x48], 0x08
    CallAt(c, R32(0x92220Cu), 0x005CB005);  // 005CAFFF call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005CB005 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 005CB008 lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 005CB00C mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x005CB015);  // 005CB010 call 0x0011D640
    c.edx = R32(0x921EBCu);  // 005CB015 mov edx, [0x00921EBC]
    c.eax = 0x9BCFE79Fu;  // 005CB01B mov eax, 0x9BCFE79F
    Push(c, c.eax);  // 005CB020 push eax
    Push(c, c.ecx);  // 005CB021 push ecx
    c.ecx = R32(c.edx + 0x848u);  // 005CB022 mov ecx, [edx+0x848]
    c.eax = c.esp;  // 005CB028 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005CB02A mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 005CB02E mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005CB035);  // 005CB030 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005CB035 add esp, 0x08
    Push(c, 0x80A6D8u);  // 005CB038 push 0x80A6D8
    c.ecx = c.esp + 0x18u;  // 005CB03D lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005CB046);  // 005CB041 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005CB046 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x8B8u);  // 005CB04C mov eax, [edx+0x8B8]
    Push(c, c.ebp);  // 005CB052 push ebp
    Push(c, 0x9BCFE79Fu);  // 005CB053 push 0x9BCFE79F
    c.ecx = c.esp + 0x1Cu;  // 005CB058 lea ecx, [esp+0x1C]
    W8(c.esp + 0x40u, uint8_t(0x9u));  // 005CB05C mov byte ptr [esp+0x40], 0x09
    Push(c, c.ecx);  // 005CB061 push ecx
    Push(c, c.eax);  // 005CB062 push eax
    CallAt(c, R32(0x92220Cu), 0x005CB069);  // 005CB063 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005CB069 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 005CB06C lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 005CB070 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x005CB079);  // 005CB074 call 0x0011D640
    c.eax = R32(c.esp + 0x24u);  // 005CB079 mov eax, [esp+0x24]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 005CB07F mov byte ptr [esp+0x38], 0x01
    if (ua != ub) {  // 005CB084 jz 0x005CB08F
        Push(c, c.eax);  // 005CB086 push eax
        CallAt(c, 0x002F5E10, 0x005CB08C);  // 005CB087 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005CB08C add esp, 0x04
    }
    c.eax = R32(c.esp + 0x18u);  // 005CB08F mov eax, [esp+0x18]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 005CB095 mov dword ptr [esp+0x38], 0xFFFFFFFF
    if (ua != ub) {  // 005CB09D jz 0x005CB0A8
        Push(c, c.eax);  // 005CB09F push eax
        CallAt(c, 0x002F5E10, 0x005CB0A5);  // 005CB0A0 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005CB0A5 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x30u);  // 005CB0A8 mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 005CB0AC pop edi
    c.esi = Pop(c);  // 005CB0AD pop esi
    c.ebp = Pop(c);  // 005CB0AE pop ebp
    W32(c.fs_base, c.ecx);  // 005CB0AF mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005CB0B6 pop ebx
    c.esp = c.esp + 0x2Cu;  // 005CB0B7 add esp, 0x2C
    return Ret(c);  // 005CB0BA ret
}

// BroLvl_gela_Event2Exit_WaitTillLoop_5CC390 (005CC390): the texts trig_evnt02_exit, SQD_KEL_INA_02_Incoming, artillery_sand, pos_event02_cruiser_exp, ent_evnt02_mgunnerC, script_origin, 250, trig_evnt02_kcheck250, SQD_HAW_MVT_04_LetsGo, 300; calls ScriptString_FromText, BroLvl_gela_WaitNotify_5BD690, ScriptString_Release, Scr_WaitTill, Scr_WaitFrames, Scr_GetArgStrings, DynArray_Resize, BroScr_DeathPhysicsLaunchNoForce, ScriptString_Copy, Mission_StartThread13D650, BroLvl_gela_SetFriendlyChain, BroLvl_gela_DelayedTriggerOff_Wait_5C30F0, BroLvl_gela_ObjectiveThread, Scr_Free; the script interface's 0x9221A4, 0x92220C, 0x9221C4, 0x9221DC, 0x922B20, 0x9222F0, 0x92221C, 0x922B90, 0x922558, 0x9223A0; a loop; an SEH frame
void BroLvl_gela_Event2Exit_WaitTillLoop_5CC390(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005CC390 push 0xFFFFFFFF
    Push(c, 0x34FEDDu);  // 005CC392 push 0x34FEDD
    c.eax = R32(c.fs_base);  // 005CC397 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005CC39D push eax
    W32(c.fs_base, c.esp);  // 005CC39E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x3Cu;  // 005CC3A5 sub esp, 0x3C
    Push(c, c.ebx);  // 005CC3A8 push ebx
    Push(c, c.ebp);  // 005CC3A9 push ebp
    Push(c, c.esi);  // 005CC3AA push esi
    Push(c, c.edi);  // 005CC3AB push edi
    c.eax = 0xD786B4Cu;  // 005CC3AC mov eax, 0xD786B4C
    Push(c, c.eax);  // 005CC3B1 push eax
    Push(c, c.ecx);  // 005CC3B2 push ecx
    c.ecx = c.esp;  // 005CC3B3 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005CC3B5 mov [esp+0x1C], esp
    Push(c, 0x80A980u);  // 005CC3B9 push 0x80A980
    CallAt(c, 0x0011EB50, 0x005CC3C3);  // 005CC3BE call 0x0011EB50
    CallAt(c, 0x005BD690, 0x005CC3C8);  // 005CC3C3 call 0x005BD690
    c.eax = R32(0x921EBCu);  // 005CC3C8 mov eax, [0x00921EBC]
    c.ebp = 0u;  // 005CC3CD xor ebp, ebp
    c.esp = c.esp + 0x8u;  // 005CC3CF add esp, 0x08
    if (c.eax != c.ebp) {  // 005CC3D4 jz 0x005CC3DB
        c.eax = c.eax + 0x4u;  // 005CC3D6 add eax, 0x04
        goto loc_005CC3DD;  // 005CC3D9 jmp 0x005CC3DD
    }
    c.eax = 0u;  // 005CC3DB xor eax, eax
loc_005CC3DD:
    c.eax = R32(c.eax);  // 005CC3DD mov eax, [eax]
    Push(c, 0xCEF4C6B0u);  // 005CC3DF push 0xCEF4C6B0
    Push(c, c.eax);  // 005CC3E4 push eax
    CallAt(c, R32(0x9221A4u), 0x005CC3EB);  // 005CC3E5 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 005CC3EB add esp, 0x08
    Push(c, 0x7FB878u);  // 005CC3EE push 0x7FB878
    c.ecx = c.esp + 0x14u;  // 005CC3F3 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CC3FC);  // 005CC3F7 call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005CC3FC mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x840u);  // 005CC401 mov eax, [eax+0x840]
    Push(c, c.ebp);  // 005CC407 push ebp
    Push(c, 0x9BCFE79Fu);  // 005CC408 push 0x9BCFE79F
    c.ecx = c.esp + 0x18u;  // 005CC40D lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005CC411 push ecx
    Push(c, c.eax);  // 005CC412 push eax
    W32(c.esp + 0x64u, c.ebp);  // 005CC413 mov [esp+0x64], ebp
    CallAt(c, R32(0x92220Cu), 0x005CC41D);  // 005CC417 call [0x0092220C]
    c.esi = c.esi | 0xFFFFFFFFu;  // 005CC41D or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 005CC420 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005CC423 lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.esi);  // 005CC427 mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x005CC430);  // 005CC42B call 0x0011D640
    c.edx = R32(0x921EBCu);  // 005CC430 mov edx, [0x00921EBC]
    c.eax = 0x9BCFE79Fu;  // 005CC436 mov eax, 0x9BCFE79F
    Push(c, c.eax);  // 005CC43B push eax
    Push(c, c.ecx);  // 005CC43C push ecx
    c.ecx = R32(c.edx + 0x840u);  // 005CC43D mov ecx, [edx+0x840]
    c.eax = c.esp;  // 005CC443 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005CC445 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 005CC449 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005CC450);  // 005CC44B call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005CC450 add esp, 0x08
    Push(c, 0x80A850u);  // 005CC453 push 0x80A850
    c.ecx = c.esp + 0x18u;  // 005CC458 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005CC461);  // 005CC45C call 0x0011EB50
    Push(c, 0x80A968u);  // 005CC461 push 0x80A968
    c.ecx = c.esp + 0x14u;  // 005CC466 lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, 0x1u);  // 005CC46A mov dword ptr [esp+0x58], 0x01
    CallAt(c, 0x0011EB50, 0x005CC477);  // 005CC472 call 0x0011EB50
    Push(c, c.ebp);  // 005CC477 push ebp
    Push(c, c.ebp);  // 005CC478 push ebp
    Push(c, c.ebp);  // 005CC479 push ebp
    c.edx = c.esp + 0x1Cu;  // 005CC47A lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005CC47E push 0xD786B4C
    Push(c, c.edx);  // 005CC483 push edx
    W8(c.esp + 0x68u, uint8_t(0x2u));  // 005CC484 mov byte ptr [esp+0x68], 0x02
    CallAt(c, R32(0x9221C4u), 0x005CC48F);  // 005CC489 call [0x009221C4]
    Push(c, c.ebp);  // 005CC48F push ebp
    Push(c, c.ebp);  // 005CC490 push ebp
    Push(c, c.ebp);  // 005CC491 push ebp
    c.ecx = c.esp + 0x34u;  // 005CC492 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 005CC496 push ecx
    Push(c, c.eax);  // 005CC497 push eax
    CallAt(c, R32(0x9221DCu), 0x005CC49E);  // 005CC498 call [0x009221DC]
    c.esp = c.esp + 0x28u;  // 005CC49E add esp, 0x28
    c.ecx = c.esp + 0x10u;  // 005CC4A1 lea ecx, [esp+0x10]
    W8(c.esp + 0x54u, uint8_t(0x1u));  // 005CC4A5 mov byte ptr [esp+0x54], 0x01
    CallAt(c, 0x0011D640, 0x005CC4AF);  // 005CC4AA call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 005CC4AF lea ecx, [esp+0x14]
    W32(c.esp + 0x54u, c.esi);  // 005CC4B3 mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x005CC4BC);  // 005CC4B7 call 0x0011D640
    Push(c, c.ebp);  // 005CC4BC push ebp
    CallAt(c, 0x0011E540, 0x005CC4C2);  // 005CC4BD call 0x0011E540
    c.esp = c.esp + 0x4u;  // 005CC4C2 add esp, 0x04
    W32(c.esp + 0x1Cu, c.ebp);  // 005CC4C5 mov [esp+0x1C], ebp
    W32(c.esp + 0x20u, c.ebp);  // 005CC4C9 mov [esp+0x20], ebp
    W32(c.esp + 0x24u, c.ebp);  // 005CC4CD mov [esp+0x24], ebp
    Push(c, 0x80A954u);  // 005CC4D1 push 0x80A954
    c.ecx = c.esp + 0x18u;  // 005CC4D6 lea ecx, [esp+0x18]
    W32(c.esp + 0x58u, 0x3u);  // 005CC4DA mov dword ptr [esp+0x58], 0x03
    CallAt(c, 0x0011EB50, 0x005CC4E7);  // 005CC4E2 call 0x0011EB50
    Push(c, c.ebp);  // 005CC4E7 push ebp
    c.edx = c.esp + 0x20u;  // 005CC4E8 lea edx, [esp+0x20]
    W8(c.esp + 0x58u, uint8_t(0x4u));  // 005CC4EC mov byte ptr [esp+0x58], 0x04
    c.eax = 0x2D36ED4Eu;  // 005CC4F1 mov eax, 0x2D36ED4E
    Push(c, c.edx);  // 005CC4F6 push edx
    Push(c, c.eax);  // 005CC4F7 push eax
    c.eax = c.esp + 0x20u;  // 005CC4F8 lea eax, [esp+0x20]
    Push(c, c.eax);  // 005CC4FC push eax
    CallAt(c, 0x0011F5D0, 0x005CC502);  // 005CC4FD call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005CC502 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 005CC505 lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0x3u));  // 005CC509 mov byte ptr [esp+0x54], 0x03
    CallAt(c, 0x0011D640, 0x005CC513);  // 005CC50E call 0x0011D640
    Push(c, 0x83AB88u);  // 005CC513 push 0x83AB88
    c.ecx = c.esp + 0x18u;  // 005CC518 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005CC521);  // 005CC51C call 0x0011EB50
    c.ecx = R32(0x921EBCu);  // 005CC521 mov ecx, [0x00921EBC]
    c.edx = R32(c.ecx + 0x7F8u);  // 005CC527 mov edx, [ecx+0x7F8]
    Push(c, c.edx);  // 005CC52D push edx
    c.eax = c.esp + 0x44u;  // 005CC52E lea eax, [esp+0x44]
    Push(c, c.eax);  // 005CC532 push eax
    W8(c.esp + 0x5Cu, uint8_t(0x5u));  // 005CC533 mov byte ptr [esp+0x5C], 0x05
    CallAt(c, R32(0x922B20u), 0x005CC53E);  // 005CC538 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005CC53E mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 005CC540 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005CC543 mov eax, [eax+0x08]
    W32(c.esp + 0x30u, c.ecx);  // 005CC546 mov [esp+0x30], ecx
    LoadSS(c, 2, R32(c.esp + 0x30u));  // 005CC54A movss xmm2, dword ptr [esp+0x30]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(0x83F11Cu));  // 005CC550 addss xmm2, [0x0083F11C]
    W32(c.esp + 0x34u, c.edx);  // 005CC558 mov [esp+0x34], edx
    LoadSS(c, 1, R32(c.esp + 0x34u));  // 005CC55C movss xmm1, dword ptr [esp+0x34]
    Push(c, c.ebp);  // 005CC562 push ebp
    c.ecx = c.esp + 0x40u;  // 005CC563 lea ecx, [esp+0x40]
    W32(c.esp + 0x3Cu, c.eax);  // 005CC567 mov [esp+0x3C], eax
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 005CC56B movss xmm0, dword ptr [esp+0x3C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB9Cu));  // 005CC571 addss xmm0, [0x0083EB9C]
    Push(c, c.ecx);  // 005CC579 push ecx
    c.edx = c.esp + 0x24u;  // 005CC57A lea edx, [esp+0x24]
    Push(c, c.edx);  // 005CC57E push edx
    W32(c.esp + 0x48u, c.xmm[2].u[0]);  // 005CC57F movss [esp+0x48], xmm2
    W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 005CC585 movss [esp+0x4C], xmm1
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 005CC58B movss [esp+0x50], xmm0
    CallAt(c, R32(0x9222F0u), 0x005CC597);  // 005CC591 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 005CC597 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 005CC59A lea ecx, [esp+0x14]
    c.ebx = c.eax;  // 005CC59E mov ebx, eax
    W8(c.esp + 0x54u, uint8_t(0x3u));  // 005CC5A0 mov byte ptr [esp+0x54], 0x03
    CallAt(c, 0x0011D640, 0x005CC5AA);  // 005CC5A5 call 0x0011D640
    c.ecx = R32(c.esp + 0x24u);  // 005CC5AA mov ecx, [esp+0x24]
    c.eax = 0u;  // 005CC5AE xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 005CC5B2 setnle al
    if (c.eax == c.ebp) goto loc_005CC668;  // 005CC5B7 jz 0x005CC668
    c.edi = 0u;  // 005CC5BD xor edi, edi
    c.esi = 0x1u;  // 005CC5BF mov esi, 0x01
loc_005CC5C4:
    c.ebp = c.esi - 0x1u;  // 005CC5C4 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 005CC5C9 jnb 0x005CC5D3
        c.eax = R32(c.esp + 0x1Cu);  // 005CC5CB mov eax, [esp+0x1C]
        c.eax = c.eax + c.edi;  // 005CC5CF add eax, edi
        goto loc_005CC5E8;  // 005CC5D1 jmp 0x005CC5E8
    }
    c.ecx = c.esi + 0x3u;  // 005CC5D3 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005CC5D6 push ecx
    Push(c, c.esi);  // 005CC5D7 push esi
    c.ecx = c.esp + 0x24u;  // 005CC5D8 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x005CC5E1);  // 005CC5DC call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 005CC5E1 mov edx, [esp+0x1C]
    c.eax = c.edi + c.edx * 1;  // 005CC5E5 lea eax, [edi+edx*1]
loc_005CC5E8:
    c.eax = R32(c.eax);  // 005CC5E8 mov eax, [eax]
    Push(c, c.eax);  // 005CC5EA push eax
    CallAt(c, R32(0x92221Cu), 0x005CC5F1);  // 005CC5EB call [0x0092221C]
    c.esp = c.esp + 0x4u;  // 005CC5F1 add esp, 0x04
    if (c.eax == 0) goto loc_005CC64A;  // 005CC5F6 jz 0x005CC64A
    LoadSS(c, 0, R32(0x83F27Cu));  // 005CC5F8 movss xmm0, dword ptr [0x0083F27C]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 005CC600 movss [esp+0x18], xmm0
    c.eax = R32(c.esp + 0x18u);  // 005CC606 mov eax, [esp+0x18]
    Push(c, c.eax);  // 005CC60A push eax
    Push(c, c.ecx);  // 005CC60B push ecx
    c.eax = c.esp;  // 005CC60C mov eax, esp
    W32(c.eax, c.ebx);  // 005CC60E mov [eax], ebx
    ua = c.ebp; ub = R32(c.esp + 0x2Cu);
    W32(c.esp + 0x1Cu, c.esp);  // 005CC614 mov [esp+0x1C], esp
    if (ua < ub) {  // 005CC618 jnb 0x005CC623
        c.ecx = R32(c.esp + 0x24u);  // 005CC61A mov ecx, [esp+0x24]
        c.eax = c.edi + c.ecx * 1;  // 005CC61E lea eax, [edi+ecx*1]
        goto loc_005CC637;  // 005CC621 jmp 0x005CC637
    }
    c.edx = c.esi + 0x3u;  // 005CC623 lea edx, [esi+0x03]
    Push(c, c.edx);  // 005CC626 push edx
    Push(c, c.esi);  // 005CC627 push esi
    c.ecx = c.esp + 0x2Cu;  // 005CC628 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x005CC631);  // 005CC62C call 0x00015A90
    c.eax = R32(c.esp + 0x24u);  // 005CC631 mov eax, [esp+0x24]
    c.eax = c.eax + c.edi;  // 005CC635 add eax, edi
loc_005CC637:
    c.edx = R32(c.eax);  // 005CC637 mov edx, [eax]
    Push(c, c.ecx);  // 005CC639 push ecx
    c.ecx = c.esp;  // 005CC63A mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 005CC63C mov [esp+0x20], esp
    W32(c.ecx, c.edx);  // 005CC640 mov [ecx], edx
    CallAt(c, 0x001285E0, 0x005CC647);  // 005CC642 call 0x001285E0
    c.esp = c.esp + 0xCu;  // 005CC647 add esp, 0x0C
loc_005CC64A:
    c.ecx = R32(c.esp + 0x24u);  // 005CC64A mov ecx, [esp+0x24]
    c.esi = c.esi + 1u;  // 005CC64E inc esi
    c.edx = 0u;  // 005CC64F xor edx, edx
    c.eax = c.esi - 0x1u;  // 005CC651 lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 005CC654 add edi, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 005CC659 setl dl
    c.eax = c.edx;  // 005CC65C mov eax, edx
    if (c.eax != 0) goto loc_005CC5C4;  // 005CC660 jnz 0x005CC5C4
    c.ebp = 0u;  // 005CC666 xor ebp, ebp
loc_005CC668:
    Push(c, c.ebp);  // 005CC668 push ebp
    CallAt(c, 0x0011E540, 0x005CC66E);  // 005CC669 call 0x0011E540
    c.ecx = R32(c.esp + 0x28u);  // 005CC66E mov ecx, [esp+0x28]
    c.eax = 0u;  // 005CC672 xor eax, eax
    c.esp = c.esp + 0x4u;  // 005CC674 add esp, 0x04
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 005CC679 setnle al
    if (c.eax == c.ebp) goto loc_005CC772;  // 005CC67E jz 0x005CC772
    c.edi = 0u;  // 005CC684 xor edi, edi
    c.esi = 0x1u;  // 005CC686 mov esi, 0x01
    goto loc_005CC690;  // 005CC68B jmp 0x005CC690
loc_005CC690:
    c.ebp = c.esi - 0x1u;  // 005CC690 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 005CC695 jnb 0x005CC69F
        c.eax = R32(c.esp + 0x1Cu);  // 005CC697 mov eax, [esp+0x1C]
        c.eax = c.eax + c.edi;  // 005CC69B add eax, edi
        goto loc_005CC6B4;  // 005CC69D jmp 0x005CC6B4
    }
    c.ecx = c.esi + 0x3u;  // 005CC69F lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005CC6A2 push ecx
    Push(c, c.esi);  // 005CC6A3 push esi
    c.ecx = c.esp + 0x24u;  // 005CC6A4 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x005CC6AD);  // 005CC6A8 call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 005CC6AD mov edx, [esp+0x1C]
    c.eax = c.edi + c.edx * 1;  // 005CC6B1 lea eax, [edi+edx*1]
loc_005CC6B4:
    c.eax = R32(c.eax);  // 005CC6B4 mov eax, [eax]
    Push(c, c.eax);  // 005CC6B6 push eax
    CallAt(c, R32(0x92221Cu), 0x005CC6BD);  // 005CC6B7 call [0x0092221C]
    c.esp = c.esp + 0x4u;  // 005CC6BD add esp, 0x04
    if (c.eax == 0) goto loc_005CC754;  // 005CC6C2 jz 0x005CC754
    c.xmm[0] = X86Xmm{};  // 005CC6C8 xorps xmm0, xmm0
    ua = c.ebp; ub = R32(c.esp + 0x24u);
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005CC6CF movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005CC6D5 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 005CC6DB movss [esp+0x3C], xmm0
    if (ua < ub) {  // 005CC6E1 jnb 0x005CC6EB
        c.eax = R32(c.esp + 0x1Cu);  // 005CC6E3 mov eax, [esp+0x1C]
        c.eax = c.eax + c.edi;  // 005CC6E7 add eax, edi
        goto loc_005CC700;  // 005CC6E9 jmp 0x005CC700
    }
    c.ecx = c.esi + 0x3u;  // 005CC6EB lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005CC6EE push ecx
    Push(c, c.esi);  // 005CC6EF push esi
    c.ecx = c.esp + 0x24u;  // 005CC6F0 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x005CC6F9);  // 005CC6F4 call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 005CC6F9 mov edx, [esp+0x1C]
    c.eax = c.edi + c.edx * 1;  // 005CC6FD lea eax, [edi+edx*1]
loc_005CC700:
    c.eax = R32(c.eax);  // 005CC700 mov eax, [eax]
    Push(c, c.eax);  // 005CC702 push eax
    CallAt(c, R32(0x922B90u), 0x005CC709);  // 005CC703 call [0x00922B90]
    c.eax = c.eax + 0x64u;  // 005CC709 add eax, 0x64
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 005CC70C cvtsi2ss xmm0, eax
    c.eax = R32(c.esp + 0x28u);  // 005CC710 mov eax, [esp+0x28]
    c.esp = c.esp + 0x4u;  // 005CC714 add esp, 0x04
    ua = c.ebp; ub = c.eax;
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 005CC719 movss [esp+0x18], xmm0
    if (ua < ub) {  // 005CC71F jnb 0x005CC72A
        c.ecx = R32(c.esp + 0x1Cu);  // 005CC721 mov ecx, [esp+0x1C]
        c.eax = c.edi + c.ecx * 1;  // 005CC725 lea eax, [edi+ecx*1]
        goto loc_005CC73E;  // 005CC728 jmp 0x005CC73E
    }
    c.edx = c.esi + 0x3u;  // 005CC72A lea edx, [esi+0x03]
    Push(c, c.edx);  // 005CC72D push edx
    Push(c, c.esi);  // 005CC72E push esi
    c.ecx = c.esp + 0x24u;  // 005CC72F lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x005CC738);  // 005CC733 call 0x00015A90
    c.eax = R32(c.esp + 0x1Cu);  // 005CC738 mov eax, [esp+0x1C]
    c.eax = c.eax + c.edi;  // 005CC73C add eax, edi
loc_005CC73E:
    c.edx = R32(c.esp + 0x18u);  // 005CC73E mov edx, [esp+0x18]
    c.eax = R32(c.eax);  // 005CC742 mov eax, [eax]
    c.ecx = c.esp + 0x34u;  // 005CC744 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 005CC748 push ecx
    Push(c, c.edx);  // 005CC749 push edx
    Push(c, c.eax);  // 005CC74A push eax
    CallAt(c, R32(0x922558u), 0x005CC751);  // 005CC74B call [0x00922558]
    c.esp = c.esp + 0xCu;  // 005CC751 add esp, 0x0C
loc_005CC754:
    c.ecx = R32(c.esp + 0x24u);  // 005CC754 mov ecx, [esp+0x24]
    c.esi = c.esi + 1u;  // 005CC758 inc esi
    c.edx = 0u;  // 005CC759 xor edx, edx
    c.eax = c.esi - 0x1u;  // 005CC75B lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 005CC75E add edi, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 005CC763 setl dl
    c.eax = c.edx;  // 005CC766 mov eax, edx
    if (c.eax != 0) goto loc_005CC690;  // 005CC76A jnz 0x005CC690
    c.ebp = 0u;  // 005CC770 xor ebp, ebp
loc_005CC772:
    Push(c, c.ecx);  // 005CC772 push ecx
    c.ecx = c.esp;  // 005CC773 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005CC775 mov [esp+0x1C], esp
    Push(c, 0x922E90u);  // 005CC779 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x005CC783);  // 005CC77E call 0x0011D5E0
    Push(c, c.ecx);  // 005CC783 push ecx
    c.eax = c.esp;  // 005CC784 mov eax, esp
    W32(c.eax, 0x1u);  // 005CC786 mov dword ptr [eax], 0x01
    W32(c.esp + 0x20u, c.esp);  // 005CC78C mov [esp+0x20], esp
    Push(c, c.ecx);  // 005CC790 push ecx
    c.eax = c.esp;  // 005CC791 mov eax, esp
    W32(c.eax, 0x1u);  // 005CC793 mov dword ptr [eax], 0x01
    W32(c.esp + 0x24u, c.esp);  // 005CC799 mov [esp+0x24], esp
    Push(c, c.ecx);  // 005CC79D push ecx
    c.eax = c.esp;  // 005CC79E mov eax, esp
    W32(c.eax, 0x2u);  // 005CC7A0 mov dword ptr [eax], 0x02
    W32(c.esp + 0x28u, c.esp);  // 005CC7A6 mov [esp+0x28], esp
    Push(c, c.ecx);  // 005CC7AA push ecx
    c.eax = c.esp;  // 005CC7AB mov eax, esp
    W32(c.eax, 0x1u);  // 005CC7AD mov dword ptr [eax], 0x01
    W32(c.esp + 0x2Cu, c.esp);  // 005CC7B3 mov [esp+0x2C], esp
    Push(c, c.ecx);  // 005CC7B7 push ecx
    c.eax = c.esp;  // 005CC7B8 mov eax, esp
    W32(c.eax, 0x3u);  // 005CC7BA mov dword ptr [eax], 0x03
    W32(c.esp + 0x30u, c.esp);  // 005CC7C0 mov [esp+0x30], esp
    Push(c, c.ecx);  // 005CC7C4 push ecx
    c.ecx = R32(0x921EBCu);  // 005CC7C5 mov ecx, [0x00921EBC]
    c.edx = R32(c.ecx + 0x7F8u);  // 005CC7CB mov edx, [ecx+0x7F8]
    c.eax = c.esp;  // 005CC7D1 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 005CC7D3 mov [esp+0x34], esp
    W32(c.eax, c.edx);  // 005CC7D7 mov [eax], edx
    CallAt(c, 0x00145000, 0x005CC7DE);  // 005CC7D9 call 0x00145000
    c.esp = c.esp + 0x18u;  // 005CC7DE add esp, 0x18
    c.ecx = c.esp;  // 005CC7E1 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005CC7E3 mov [esp+0x1C], esp
    Push(c, 0x834AE8u);  // 005CC7E7 push 0x834AE8
    CallAt(c, 0x0011EB50, 0x005CC7F1);  // 005CC7EC call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005CC7F6);  // 005CC7F1 call 0x005BD570
    c.eax = R32(0x921EBCu);  // 005CC7F6 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x8B4u);  // 005CC7FB mov ecx, [eax+0x8B4]
    c.edx = 0u;  // 005CC801 xor edx, edx
    c.esp = c.esp + 0x4u;  // 005CC803 add esp, 0x04
    c.esi = 0u;  // 005CC806 xor esi, esi
    SetLow8(c.edx, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 005CC80A setnle dl
    c.ecx = c.edx;  // 005CC80D mov ecx, edx
    if (c.ecx == c.ebp) goto loc_005CC862;  // 005CC811 jz 0x005CC862
loc_005CC813:
    c.edi = c.eax + 0x8ACu;  // 005CC813 lea edi, [eax+0x8AC]
    if (c.esi < R32(c.edi + 0x8u)) {  // 005CC81C jnb 0x005CC825
        c.eax = R32(c.edi);  // 005CC81E mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 005CC820 lea eax, [eax+esi*4]
        goto loc_005CC839;  // 005CC823 jmp 0x005CC839
    }
    c.eax = c.esi + 0x1u;  // 005CC825 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005CC828 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005CC82B push ecx
    Push(c, c.eax);  // 005CC82C push eax
    c.ecx = c.edi;  // 005CC82D mov ecx, edi
    CallAt(c, 0x00015A90, 0x005CC834);  // 005CC82F call 0x00015A90
    c.edx = R32(c.edi);  // 005CC834 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 005CC836 lea eax, [edx+esi*4]
loc_005CC839:
    c.eax = R32(c.eax);  // 005CC839 mov eax, [eax]
    Push(c, c.ebp);  // 005CC83B push ebp
    Push(c, 0x1u);  // 005CC83C push 0x01
    Push(c, c.ebp);  // 005CC83E push ebp
    Push(c, c.eax);  // 005CC83F push eax
    CallAt(c, R32(0x9223A0u), 0x005CC846);  // 005CC840 call [0x009223A0]
    c.eax = R32(0x921EBCu);  // 005CC846 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x8B4u);  // 005CC84B mov ecx, [eax+0x8B4]
    c.esp = c.esp + 0x10u;  // 005CC851 add esp, 0x10
    c.edx = 0u;  // 005CC854 xor edx, edx
    c.esi = c.esi + 1u;  // 005CC856 inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 005CC859 setl dl
    c.ecx = c.edx;  // 005CC85C mov ecx, edx
    if (c.ecx != c.ebp) goto loc_005CC813;  // 005CC860 jnz 0x005CC813
loc_005CC862:
    Push(c, c.ecx);  // 005CC862 push ecx
    c.ecx = c.esp;  // 005CC863 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005CC865 mov [esp+0x1C], esp
    Push(c, 0x80A93Cu);  // 005CC869 push 0x80A93C
    CallAt(c, 0x0011EB50, 0x005CC873);  // 005CC86E call 0x0011EB50
    CallAt(c, 0x005C30F0, 0x005CC878);  // 005CC873 call 0x005C30F0
    c.esp = c.esp + 0x4u;  // 005CC878 add esp, 0x04
    Push(c, 0x80A924u);  // 005CC87B push 0x80A924
    c.ecx = c.esp + 0x1Cu;  // 005CC880 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005CC889);  // 005CC884 call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005CC889 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x864u);  // 005CC88E mov eax, [eax+0x864]
    Push(c, c.ebp);  // 005CC894 push ebp
    Push(c, 0x9BCFE79Fu);  // 005CC895 push 0x9BCFE79F
    c.ecx = c.esp + 0x20u;  // 005CC89A lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005CC89E push ecx
    Push(c, c.eax);  // 005CC89F push eax
    W8(c.esp + 0x64u, uint8_t(0x6u));  // 005CC8A0 mov byte ptr [esp+0x64], 0x06
    CallAt(c, R32(0x92220Cu), 0x005CC8AB);  // 005CC8A5 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005CC8AB add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 005CC8AE lea ecx, [esp+0x18]
    W8(c.esp + 0x54u, uint8_t(0x3u));  // 005CC8B2 mov byte ptr [esp+0x54], 0x03
    CallAt(c, 0x0011D640, 0x005CC8BC);  // 005CC8B7 call 0x0011D640
    c.edx = R32(0x921EBCu);  // 005CC8BC mov edx, [0x00921EBC]
    c.eax = 0x9BCFE79Fu;  // 005CC8C2 mov eax, 0x9BCFE79F
    Push(c, c.eax);  // 005CC8C7 push eax
    Push(c, c.ecx);  // 005CC8C8 push ecx
    c.ecx = R32(c.edx + 0x864u);  // 005CC8C9 mov ecx, [edx+0x864]
    c.eax = c.esp;  // 005CC8CF mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005CC8D1 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 005CC8D5 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005CC8DC);  // 005CC8D7 call 0x0011E570
    c.edx = R32(0x921EBCu);  // 005CC8DC mov edx, [0x00921EBC]
    W8(c.edx + 0x8D0u, uint8_t(0x1u));  // 005CC8E2 mov byte ptr [edx+0x8D0], 0x01
    c.eax = R32(0x921EBCu);  // 005CC8E9 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005CC8EE add esp, 0x08
    if (c.eax != c.ebp) {  // 005CC8F3 jz 0x005CC8FA
        c.ecx = c.eax + 0x4u;  // 005CC8F5 lea ecx, [eax+0x04]
        goto loc_005CC8FC;  // 005CC8F8 jmp 0x005CC8FC
    }
    c.ecx = 0u;  // 005CC8FA xor ecx, ecx
loc_005CC8FC:
    Push(c, c.ecx);  // 005CC8FC push ecx
    c.eax = c.esp;  // 005CC8FD mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005CC8FF mov [esp+0x18], esp
    Push(c, c.ecx);  // 005CC903 push ecx
    W32(c.eax, 0x4u);  // 005CC904 mov dword ptr [eax], 0x04
    c.ecx = R32(c.ecx);  // 005CC90A mov ecx, [ecx]
    c.eax = c.esp;  // 005CC90C mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005CC90E mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 005CC912 mov [eax], ecx
    CallAt(c, 0x005BCA20, 0x005CC919);  // 005CC914 call 0x005BCA20
    c.esp = c.esp + 0x4u;  // 005CC919 add esp, 0x04
    c.ecx = c.esp;  // 005CC91C mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005CC91E mov [esp+0x18], esp
    Push(c, 0x809390u);  // 005CC922 push 0x809390
    CallAt(c, 0x0011EB50, 0x005CC92C);  // 005CC927 call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005CC931);  // 005CC92C call 0x005BD570
    c.eax = R32(c.esp + 0x20u);  // 005CC931 mov eax, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 005CC935 add esp, 0x04
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 005CC93A mov dword ptr [esp+0x54], 0xFFFFFFFF
    if (ua != ub) {  // 005CC942 jz 0x005CC94D
        Push(c, c.eax);  // 005CC944 push eax
        CallAt(c, 0x002F5E10, 0x005CC94A);  // 005CC945 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005CC94A add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x4Cu);  // 005CC94D mov ecx, [esp+0x4C]
    c.edi = Pop(c);  // 005CC951 pop edi
    c.esi = Pop(c);  // 005CC952 pop esi
    c.ebp = Pop(c);  // 005CC953 pop ebp
    W32(c.fs_base, c.ecx);  // 005CC954 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005CC95B pop ebx
    c.esp = c.esp + 0x48u;  // 005CC95C add esp, 0x48
    return Ret(c);  // 005CC95F ret
}

// BroLvl_gela_Event9Kilgore_WaitNotify_5D2A60 (005D2A60): the texts gela_zone09, ent_evnt09_col_kilgore, finished spawning, delaney, Lt.Delaney, ent_evnt09_col_kilgore_2, denley, Pvt.Denley, trig_evnt09_ranger_hq, targetname, node_evnt09_ranger_col_defend, goal; calls ScriptString_FromText, ScriptString_Release, ScrWait_NotifyName, ScriptString_Copy, BroScr_PutGunInHand, Scr_WaitTill, Scr_Wait, Scr_Free; the script interface's 0x922494, 0x9224A8, 0x9221C4, 0x922520, 0x922DF4, 0x922C44, 0x922D2C, 0x9223A0, 0x922928, 0x92216C, 0x92255C, 0x922848, 0x92284C, 0x9221A4, 0x9221CC, 0x922688, 0x922540; an SEH frame
void BroLvl_gela_Event9Kilgore_WaitNotify_5D2A60(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005D2A60 push 0xFFFFFFFF
    Push(c, 0x35069Du);  // 005D2A62 push 0x35069D
    c.eax = R32(c.fs_base);  // 005D2A67 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005D2A6D push eax
    W32(c.fs_base, c.esp);  // 005D2A6E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 005D2A75 sub esp, 0x10
    Push(c, c.ebx);  // 005D2A78 push ebx
    Push(c, c.esi);  // 005D2A79 push esi
    c.ebx = 0u;  // 005D2A7A xor ebx, ebx
    Push(c, 0x8091F4u);  // 005D2A7C push 0x8091F4
    c.ecx = c.esp + 0xCu;  // 005D2A81 lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, c.ebx);  // 005D2A85 mov [esp+0x24], ebx
    CallAt(c, 0x0011EB50, 0x005D2A8E);  // 005D2A89 call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 005D2A8E lea eax, [esp+0x08]
    Push(c, c.eax);  // 005D2A92 push eax
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 005D2A93 mov byte ptr [esp+0x24], 0x01
    CallAt(c, R32(0x922494u), 0x005D2A9E);  // 005D2A98 call [0x00922494]
    Push(c, c.eax);  // 005D2A9E push eax
    CallAt(c, R32(0x9224A8u), 0x005D2AA5);  // 005D2A9F call [0x009224A8]
    c.esp = c.esp + 0x8u;  // 005D2AA5 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 005D2AA8 lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 005D2AAC mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x005D2AB5);  // 005D2AB0 call 0x0011D640
    Push(c, 0x80B450u);  // 005D2AB5 push 0x80B450
    c.ecx = c.esp + 0xCu;  // 005D2ABA lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005D2AC3);  // 005D2ABE call 0x0011EB50
    Push(c, c.ebx);  // 005D2AC3 push ebx
    Push(c, c.ebx);  // 005D2AC4 push ebx
    Push(c, c.ebx);  // 005D2AC5 push ebx
    c.ecx = c.esp + 0x14u;  // 005D2AC6 lea ecx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 005D2ACA push 0xD786B4C
    Push(c, c.ecx);  // 005D2ACF push ecx
    W8(c.esp + 0x34u, uint8_t(0x2u));  // 005D2AD0 mov byte ptr [esp+0x34], 0x02
    CallAt(c, R32(0x9221C4u), 0x005D2ADB);  // 005D2AD5 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005D2ADB add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 005D2ADE lea ecx, [esp+0x08]
    c.esi = c.eax;  // 005D2AE2 mov esi, eax
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 005D2AE4 mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x005D2AED);  // 005D2AE8 call 0x0011D640
    Push(c, c.ebx);  // 005D2AED push ebx
    Push(c, c.esi);  // 005D2AEE push esi
    CallAt(c, R32(0x922520u), 0x005D2AF5);  // 005D2AEF call [0x00922520]
    c.edx = R32(0x921EBCu);  // 005D2AF5 mov edx, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005D2AFB add esp, 0x08
    W32(c.edx + 0x8D4u, c.eax);  // 005D2AFE mov [edx+0x8D4], eax
    Push(c, 0x7F6000u);  // 005D2B04 push 0x7F6000
    Push(c, c.ecx);  // 005D2B09 push ecx
    c.ecx = R32(0x921EBCu);  // 005D2B0A mov ecx, [0x00921EBC]
    c.edx = R32(c.ecx + 0x8D4u);  // 005D2B10 mov edx, [ecx+0x8D4]
    c.eax = c.esp;  // 005D2B16 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005D2B18 mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 005D2B1C mov [eax], edx
    CallAt(c, 0x0011E750, 0x005D2B23);  // 005D2B1E call 0x0011E750
    c.eax = R32(0x921EBCu);  // 005D2B23 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x8D4u);  // 005D2B28 mov ecx, [eax+0x8D4]
    Push(c, 0x41200000u);  // 005D2B2E push 0x41200000
    Push(c, c.ecx);  // 005D2B33 push ecx
    CallAt(c, R32(0x922DF4u), 0x005D2B3A);  // 005D2B34 call [0x00922DF4]
    c.esp = c.esp + 0x10u;  // 005D2B3A add esp, 0x10
    Push(c, 0x7F5FB4u);  // 005D2B3D push 0x7F5FB4
    c.ecx = c.esp + 0xCu;  // 005D2B42 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005D2B4B);  // 005D2B46 call 0x0011EB50
    c.esi = R32(0x921EBCu);  // 005D2B4B mov esi, [0x00921EBC]
    Push(c, c.ecx);  // 005D2B51 push ecx
    c.edx = c.esp + 0xCu;  // 005D2B52 lea edx, [esp+0x0C]
    c.ecx = c.esp;  // 005D2B56 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 005D2B58 mov [esp+0x10], esp
    Push(c, c.edx);  // 005D2B5C push edx
    W8(c.esp + 0x28u, uint8_t(0x3u));  // 005D2B5D mov byte ptr [esp+0x28], 0x03
    c.esi = c.esi + 0x8D4u;  // 005D2B62 add esi, 0x8D4
    CallAt(c, 0x0011D5E0, 0x005D2B6D);  // 005D2B68 call 0x0011D5E0
    c.eax = R32(c.esi);  // 005D2B6D mov eax, [esi]
    Push(c, c.eax);  // 005D2B6F push eax
    CallAt(c, R32(0x922C44u), 0x005D2B76);  // 005D2B70 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 005D2B76 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 005D2B79 lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 005D2B7D mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x005D2B86);  // 005D2B81 call 0x0011D640
    Push(c, 0x80B444u);  // 005D2B86 push 0x80B444
    c.ecx = c.esp + 0xCu;  // 005D2B8B lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005D2B94);  // 005D2B8F call 0x0011EB50
    W8(c.esp + 0x20u, uint8_t(0x4u));  // 005D2B94 mov byte ptr [esp+0x20], 0x04
    c.esi = R32(0x921EBCu);  // 005D2B99 mov esi, [0x00921EBC]
    Push(c, c.ecx);  // 005D2B9F push ecx
    c.edx = c.esp + 0xCu;  // 005D2BA0 lea edx, [esp+0x0C]
    c.ecx = c.esp;  // 005D2BA4 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 005D2BA6 mov [esp+0x10], esp
    Push(c, c.edx);  // 005D2BAA push edx
    c.esi = c.esi + 0x8D4u;  // 005D2BAB add esi, 0x8D4
    CallAt(c, 0x0011D5E0, 0x005D2BB6);  // 005D2BB1 call 0x0011D5E0
    c.eax = R32(c.esi);  // 005D2BB6 mov eax, [esi]
    Push(c, c.eax);  // 005D2BB8 push eax
    CallAt(c, R32(0x922D2Cu), 0x005D2BBF);  // 005D2BB9 call [0x00922D2C]
    c.esp = c.esp + 0x8u;  // 005D2BBF add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 005D2BC2 lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 005D2BC6 mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x005D2BCF);  // 005D2BCA call 0x0011D640
    c.ecx = R32(0x921EBCu);  // 005D2BCF mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x8D4u);  // 005D2BD5 mov eax, [ecx+0x8D4]
    Push(c, c.ebx);  // 005D2BDB push ebx
    Push(c, 0x1u);  // 005D2BDC push 0x01
    Push(c, 0x1u);  // 005D2BDE push 0x01
    Push(c, c.eax);  // 005D2BE0 push eax
    CallAt(c, R32(0x9223A0u), 0x005D2BE7);  // 005D2BE1 call [0x009223A0]
    c.edx = R32(0x921EBCu);  // 005D2BE7 mov edx, [0x00921EBC]
    c.esi = R32(c.edx + 0x8D4u);  // 005D2BED mov esi, [edx+0x8D4]
    Push(c, 0xCu);  // 005D2BF3 push 0x0C
    CallAt(c, R32(0x922928u), 0x005D2BFB);  // 005D2BF5 call [0x00922928]
    c.esp = c.esp + 0x14u;  // 005D2BFB add esp, 0x14
    if (c.eax != c.ebx) {  // 005D2C00 jz 0x005D2C14
        W32(c.eax, 0x7F5BA0u);  // 005D2C02 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1A95A0u);  // 005D2C08 mov dword ptr [eax+0x04], 0x1A95A0
        W32(c.eax + 0x8u, c.esi);  // 005D2C0F mov [eax+0x08], esi
        goto loc_005D2C16;  // 005D2C12 jmp 0x005D2C16
    }
    c.eax = 0u;  // 005D2C14 xor eax, eax
loc_005D2C16:
    Push(c, c.ebx);  // 005D2C16 push ebx
    Push(c, c.eax);  // 005D2C17 push eax
    Push(c, c.esi);  // 005D2C18 push esi
    Push(c, c.ebx);  // 005D2C19 push ebx
    Push(c, c.ebx);  // 005D2C1A push ebx
    Push(c, c.ebx);  // 005D2C1B push ebx
    CallAt(c, R32(0x92216Cu), 0x005D2C22);  // 005D2C1C call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005D2C22 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x8D4u);  // 005D2C27 mov eax, [eax+0x8D4]
    Push(c, c.ebx);  // 005D2C2D push ebx
    Push(c, c.eax);  // 005D2C2E push eax
    CallAt(c, R32(0x92255Cu), 0x005D2C35);  // 005D2C2F call [0x0092255C]
    c.esp = c.esp + 0x20u;  // 005D2C35 add esp, 0x20
    Push(c, 0x80B428u);  // 005D2C38 push 0x80B428
    c.ecx = c.esp + 0xCu;  // 005D2C3D lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005D2C46);  // 005D2C41 call 0x0011EB50
    Push(c, c.ebx);  // 005D2C46 push ebx
    Push(c, c.ebx);  // 005D2C47 push ebx
    Push(c, c.ebx);  // 005D2C48 push ebx
    c.ecx = c.esp + 0x14u;  // 005D2C49 lea ecx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 005D2C4D push 0xD786B4C
    Push(c, c.ecx);  // 005D2C52 push ecx
    W8(c.esp + 0x34u, uint8_t(0x5u));  // 005D2C53 mov byte ptr [esp+0x34], 0x05
    CallAt(c, R32(0x9221C4u), 0x005D2C5E);  // 005D2C58 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005D2C5E add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 005D2C61 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 005D2C65 mov esi, eax
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 005D2C67 mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x005D2C70);  // 005D2C6B call 0x0011D640
    Push(c, c.ebx);  // 005D2C70 push ebx
    Push(c, c.esi);  // 005D2C71 push esi
    CallAt(c, R32(0x922520u), 0x005D2C78);  // 005D2C72 call [0x00922520]
    c.edx = R32(0x921EBCu);  // 005D2C78 mov edx, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005D2C7E add esp, 0x08
    W32(c.edx + 0x8B8u, c.eax);  // 005D2C81 mov [edx+0x8B8], eax
    Push(c, 0x7F6000u);  // 005D2C87 push 0x7F6000
    Push(c, c.ecx);  // 005D2C8C push ecx
    c.ecx = R32(0x921EBCu);  // 005D2C8D mov ecx, [0x00921EBC]
    c.edx = R32(c.ecx + 0x8B8u);  // 005D2C93 mov edx, [ecx+0x8B8]
    c.eax = c.esp;  // 005D2C99 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005D2C9B mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 005D2C9F mov [eax], edx
    CallAt(c, 0x0011E750, 0x005D2CA6);  // 005D2CA1 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 005D2CA6 add esp, 0x08
    c.eax = 0x36B1A5u;  // 005D2CA9 mov eax, 0x36B1A5
    Push(c, c.eax);  // 005D2CAE push eax
    Push(c, c.ecx);  // 005D2CAF push ecx
    c.ecx = R32(0x921EBCu);  // 005D2CB0 mov ecx, [0x00921EBC]
    c.edx = R32(c.ecx + 0x8D4u);  // 005D2CB6 mov edx, [ecx+0x8D4]
    c.eax = c.esp;  // 005D2CBC mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005D2CBE mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 005D2CC2 mov [eax], edx
    CallAt(c, 0x001AD3F0, 0x005D2CC9);  // 005D2CC4 call 0x001AD3F0
    c.eax = R32(0x921EBCu);  // 005D2CC9 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x8B8u);  // 005D2CCE mov ecx, [eax+0x8B8]
    Push(c, 0x41200000u);  // 005D2CD4 push 0x41200000
    Push(c, c.ecx);  // 005D2CD9 push ecx
    CallAt(c, R32(0x922DF4u), 0x005D2CE0);  // 005D2CDA call [0x00922DF4]
    c.esp = c.esp + 0x10u;  // 005D2CE0 add esp, 0x10
    Push(c, 0x7F96C0u);  // 005D2CE3 push 0x7F96C0
    c.ecx = c.esp + 0xCu;  // 005D2CE8 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005D2CF1);  // 005D2CEC call 0x0011EB50
    c.esi = R32(0x921EBCu);  // 005D2CF1 mov esi, [0x00921EBC]
    Push(c, c.ecx);  // 005D2CF7 push ecx
    c.edx = c.esp + 0xCu;  // 005D2CF8 lea edx, [esp+0x0C]
    c.ecx = c.esp;  // 005D2CFC mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 005D2CFE mov [esp+0x10], esp
    Push(c, c.edx);  // 005D2D02 push edx
    W8(c.esp + 0x28u, uint8_t(0x6u));  // 005D2D03 mov byte ptr [esp+0x28], 0x06
    c.esi = c.esi + 0x8B8u;  // 005D2D08 add esi, 0x8B8
    CallAt(c, 0x0011D5E0, 0x005D2D13);  // 005D2D0E call 0x0011D5E0
    c.eax = R32(c.esi);  // 005D2D13 mov eax, [esi]
    Push(c, c.eax);  // 005D2D15 push eax
    CallAt(c, R32(0x922C44u), 0x005D2D1C);  // 005D2D16 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 005D2D1C add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 005D2D1F lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 005D2D23 mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x005D2D2C);  // 005D2D27 call 0x0011D640
    Push(c, 0x80B41Cu);  // 005D2D2C push 0x80B41C
    c.ecx = c.esp + 0xCu;  // 005D2D31 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005D2D3A);  // 005D2D35 call 0x0011EB50
    c.esi = R32(0x921EBCu);  // 005D2D3A mov esi, [0x00921EBC]
    Push(c, c.ecx);  // 005D2D40 push ecx
    c.edx = c.esp + 0xCu;  // 005D2D41 lea edx, [esp+0x0C]
    c.ecx = c.esp;  // 005D2D45 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 005D2D47 mov [esp+0x10], esp
    Push(c, c.edx);  // 005D2D4B push edx
    W8(c.esp + 0x28u, uint8_t(0x7u));  // 005D2D4C mov byte ptr [esp+0x28], 0x07
    c.esi = c.esi + 0x8B8u;  // 005D2D51 add esi, 0x8B8
    CallAt(c, 0x0011D5E0, 0x005D2D5C);  // 005D2D57 call 0x0011D5E0
    c.eax = R32(c.esi);  // 005D2D5C mov eax, [esi]
    Push(c, c.eax);  // 005D2D5E push eax
    CallAt(c, R32(0x922D2Cu), 0x005D2D65);  // 005D2D5F call [0x00922D2C]
    c.esp = c.esp + 0x8u;  // 005D2D65 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 005D2D68 lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 005D2D6C mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x005D2D75);  // 005D2D70 call 0x0011D640
    c.ecx = R32(0x921EBCu);  // 005D2D75 mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x8B8u);  // 005D2D7B mov eax, [ecx+0x8B8]
    Push(c, c.ebx);  // 005D2D81 push ebx
    Push(c, 0x1u);  // 005D2D82 push 0x01
    Push(c, 0x1u);  // 005D2D84 push 0x01
    Push(c, c.eax);  // 005D2D86 push eax
    CallAt(c, R32(0x9223A0u), 0x005D2D8D);  // 005D2D87 call [0x009223A0]
    c.edx = R32(0x921EBCu);  // 005D2D8D mov edx, [0x00921EBC]
    c.esi = R32(c.edx + 0x8B8u);  // 005D2D93 mov esi, [edx+0x8B8]
    Push(c, 0xCu);  // 005D2D99 push 0x0C
    CallAt(c, R32(0x922928u), 0x005D2DA1);  // 005D2D9B call [0x00922928]
    c.esp = c.esp + 0x14u;  // 005D2DA1 add esp, 0x14
    if (c.eax != c.ebx) {  // 005D2DA6 jz 0x005D2DBA
        W32(c.eax, 0x7F5BA0u);  // 005D2DA8 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1A95A0u);  // 005D2DAE mov dword ptr [eax+0x04], 0x1A95A0
        W32(c.eax + 0x8u, c.esi);  // 005D2DB5 mov [eax+0x08], esi
        goto loc_005D2DBC;  // 005D2DB8 jmp 0x005D2DBC
    }
    c.eax = 0u;  // 005D2DBA xor eax, eax
loc_005D2DBC:
    Push(c, c.ebx);  // 005D2DBC push ebx
    Push(c, c.eax);  // 005D2DBD push eax
    Push(c, c.esi);  // 005D2DBE push esi
    Push(c, c.ebx);  // 005D2DBF push ebx
    Push(c, c.ebx);  // 005D2DC0 push ebx
    Push(c, c.ebx);  // 005D2DC1 push ebx
    CallAt(c, R32(0x92216Cu), 0x005D2DC8);  // 005D2DC2 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005D2DC8 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x8B8u);  // 005D2DCD mov eax, [eax+0x8B8]
    Push(c, c.ebx);  // 005D2DD3 push ebx
    Push(c, c.eax);  // 005D2DD4 push eax
    CallAt(c, R32(0x92255Cu), 0x005D2DDB);  // 005D2DD5 call [0x0092255C]
    c.ecx = R32(0x921EBCu);  // 005D2DDB mov ecx, [0x00921EBC]
    c.esi = R32(c.ecx + 0x8B8u);  // 005D2DE1 mov esi, [ecx+0x8B8]
    Push(c, 0xCu);  // 005D2DE7 push 0x0C
    CallAt(c, R32(0x922928u), 0x005D2DEF);  // 005D2DE9 call [0x00922928]
    c.esp = c.esp + 0x24u;  // 005D2DEF add esp, 0x24
    if (c.eax != c.ebx) {  // 005D2DF4 jz 0x005D2E08
        W32(c.eax, 0x7F5BA0u);  // 005D2DF6 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5B82C0u);  // 005D2DFC mov dword ptr [eax+0x04], 0x5B82C0
        W32(c.eax + 0x8u, c.esi);  // 005D2E03 mov [eax+0x08], esi
        goto loc_005D2E0A;  // 005D2E06 jmp 0x005D2E0A
    }
    c.eax = 0u;  // 005D2E08 xor eax, eax
loc_005D2E0A:
    Push(c, c.ebx);  // 005D2E0A push ebx
    Push(c, c.eax);  // 005D2E0B push eax
    Push(c, c.esi);  // 005D2E0C push esi
    Push(c, c.ebx);  // 005D2E0D push ebx
    Push(c, c.ebx);  // 005D2E0E push ebx
    Push(c, c.ebx);  // 005D2E0F push ebx
    CallAt(c, R32(0x92216Cu), 0x005D2E16);  // 005D2E10 call [0x0092216C]
    c.edx = R32(0x921EBCu);  // 005D2E16 mov edx, [0x00921EBC]
    c.esi = R32(c.edx + 0x8D4u);  // 005D2E1C mov esi, [edx+0x8D4]
    Push(c, 0xCu);  // 005D2E22 push 0x0C
    CallAt(c, R32(0x922928u), 0x005D2E2A);  // 005D2E24 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 005D2E2A add esp, 0x1C
    if (c.eax != c.ebx) {  // 005D2E2F jz 0x005D2E43
        W32(c.eax, 0x7F5BA0u);  // 005D2E31 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5B8400u);  // 005D2E37 mov dword ptr [eax+0x04], 0x5B8400
        W32(c.eax + 0x8u, c.esi);  // 005D2E3E mov [eax+0x08], esi
        goto loc_005D2E45;  // 005D2E41 jmp 0x005D2E45
    }
    c.eax = 0u;  // 005D2E43 xor eax, eax
loc_005D2E45:
    Push(c, c.ebx);  // 005D2E45 push ebx
    Push(c, c.eax);  // 005D2E46 push eax
    Push(c, c.esi);  // 005D2E47 push esi
    Push(c, c.ebx);  // 005D2E48 push ebx
    Push(c, c.ebx);  // 005D2E49 push ebx
    Push(c, c.ebx);  // 005D2E4A push ebx
    CallAt(c, R32(0x92216Cu), 0x005D2E51);  // 005D2E4B call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005D2E51 add esp, 0x18
    Push(c, 0x80B404u);  // 005D2E54 push 0x80B404
    c.ecx = c.esp + 0xCu;  // 005D2E59 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005D2E62);  // 005D2E5D call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 005D2E62 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 005D2E67 push eax
    Push(c, c.ecx);  // 005D2E68 push ecx
    W32(c.esp + 0x14u, c.esp);  // 005D2E69 mov [esp+0x14], esp
    c.esi = c.esp;  // 005D2E6D mov esi, esp
    Push(c, c.ebx);  // 005D2E6F push ebx
    Push(c, c.ebx);  // 005D2E70 push ebx
    Push(c, c.ebx);  // 005D2E71 push ebx
    c.eax = c.esp + 0x1Cu;  // 005D2E72 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005D2E76 push 0xD786B4C
    Push(c, c.eax);  // 005D2E7B push eax
    W8(c.esp + 0x3Cu, uint8_t(0x8u));  // 005D2E7C mov byte ptr [esp+0x3C], 0x08
    CallAt(c, R32(0x9221C4u), 0x005D2E87);  // 005D2E81 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005D2E87 add esp, 0x14
    W32(c.esi, c.eax);  // 005D2E8A mov [esi], eax
    CallAt(c, 0x0011E570, 0x005D2E91);  // 005D2E8C call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005D2E91 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 005D2E94 lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 005D2E98 mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x005D2EA1);  // 005D2E9C call 0x0011D640
    Push(c, 0x1u);  // 005D2EA1 push 0x01
    CallAt(c, R32(0x922848u), 0x005D2EA9);  // 005D2EA3 call [0x00922848]
    c.esp = c.esp + 0x4u;  // 005D2EA9 add esp, 0x04
    CallAt(c, R32(0x92284Cu), 0x005D2EB2);  // 005D2EAC call [0x0092284C]
    c.eax = R32(0x921EBCu);  // 005D2EB2 mov eax, [0x00921EBC]
    if (c.eax != c.ebx) {  // 005D2EB9 jz 0x005D2EC0
        c.eax = c.eax + 0x4u;  // 005D2EBB add eax, 0x04
        goto loc_005D2EC2;  // 005D2EBE jmp 0x005D2EC2
    }
    c.eax = 0u;  // 005D2EC0 xor eax, eax
loc_005D2EC2:
    c.eax = R32(c.eax);  // 005D2EC2 mov eax, [eax]
    Push(c, 0xDF841F99u);  // 005D2EC4 push 0xDF841F99
    Push(c, c.eax);  // 005D2EC9 push eax
    CallAt(c, R32(0x9221A4u), 0x005D2ED0);  // 005D2ECA call [0x009221A4]
    c.eax = R32(0x921EBCu);  // 005D2ED0 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005D2ED5 add esp, 0x08
    if (c.eax != c.ebx) {  // 005D2EDA jz 0x005D2EE1
        c.eax = c.eax + 0x4u;  // 005D2EDC add eax, 0x04
        goto loc_005D2EE3;  // 005D2EDF jmp 0x005D2EE3
    }
    c.eax = 0u;  // 005D2EE1 xor eax, eax
loc_005D2EE3:
    c.eax = R32(c.eax);  // 005D2EE3 mov eax, [eax]
    Push(c, 0x79828D77u);  // 005D2EE5 push 0x79828D77
    Push(c, c.eax);  // 005D2EEA push eax
    CallAt(c, R32(0x9221A4u), 0x005D2EF1);  // 005D2EEB call [0x009221A4]
    Push(c, 0x40400000u);  // 005D2EF1 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x005D2EFB);  // 005D2EF6 call 0x0011E4F0
    c.eax = R32(0x921EBCu);  // 005D2EFB mov eax, [0x00921EBC]
    c.esp = c.esp + 0xCu;  // 005D2F00 add esp, 0x0C
    if (c.eax != c.ebx) {  // 005D2F05 jz 0x005D2F0C
        c.ecx = c.eax + 0x4u;  // 005D2F07 lea ecx, [eax+0x04]
        goto loc_005D2F0E;  // 005D2F0A jmp 0x005D2F0E
    }
    c.ecx = 0u;  // 005D2F0C xor ecx, ecx
loc_005D2F0E:
    c.eax = 0x8C577AEAu;  // 005D2F0E mov eax, 0x8C577AEA
    Push(c, c.eax);  // 005D2F13 push eax
    Push(c, c.ecx);  // 005D2F14 push ecx
    c.ecx = R32(c.ecx);  // 005D2F15 mov ecx, [ecx]
    c.eax = c.esp;  // 005D2F17 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005D2F19 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 005D2F1D mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005D2F24);  // 005D2F1F call 0x0011E570
    Push(c, 0x41200000u);  // 005D2F24 push 0x41200000
    CallAt(c, 0x0011E4F0, 0x005D2F2E);  // 005D2F29 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 005D2F2E add esp, 0x0C
    Push(c, 0x82DDA8u);  // 005D2F31 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 005D2F36 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005D2F3F);  // 005D2F3A call 0x0011EB50
    Push(c, 0x80B3E4u);  // 005D2F3F push 0x80B3E4
    c.ecx = c.esp + 0xCu;  // 005D2F44 lea ecx, [esp+0x0C]
    W8(c.esp + 0x24u, uint8_t(0x9u));  // 005D2F48 mov byte ptr [esp+0x24], 0x09
    CallAt(c, 0x0011EB50, 0x005D2F52);  // 005D2F4D call 0x0011EB50
    Push(c, c.ebx);  // 005D2F52 push ebx
    Push(c, c.ebx);  // 005D2F53 push ebx
    c.edx = c.esp + 0x14u;  // 005D2F54 lea edx, [esp+0x14]
    Push(c, c.edx);  // 005D2F58 push edx
    c.eax = c.esp + 0x14u;  // 005D2F59 lea eax, [esp+0x14]
    Push(c, c.eax);  // 005D2F5D push eax
    W8(c.esp + 0x30u, uint8_t(0xAu));  // 005D2F5E mov byte ptr [esp+0x30], 0x0A
    CallAt(c, R32(0x9221CCu), 0x005D2F69);  // 005D2F63 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 005D2F69 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x10u, c.eax);  // 005D2F6F mov [esp+0x10], eax
    if (ua == ub) {  // 005D2F73 jnz 0x005D2F79
        W32(c.esp + 0x10u, c.ebx);  // 005D2F75 mov [esp+0x10], ebx
    }
    c.ecx = c.esp + 0x8u;  // 005D2F79 lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t(0x9u));  // 005D2F7D mov byte ptr [esp+0x20], 0x09
    CallAt(c, 0x0011D640, 0x005D2F87);  // 005D2F82 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 005D2F87 lea ecx, [esp+0x0C]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 005D2F8B mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x005D2F94);  // 005D2F8F call 0x0011D640
    c.ecx = R32(0x921EBCu);  // 005D2F94 mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x8D4u);  // 005D2F9A mov eax, [ecx+0x8D4]
    c.edx = c.esp + 0x10u;  // 005D2FA0 lea edx, [esp+0x10]
    Push(c, c.edx);  // 005D2FA4 push edx
    Push(c, c.eax);  // 005D2FA5 push eax
    CallAt(c, R32(0x922688u), 0x005D2FAC);  // 005D2FA6 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 005D2FAC add esp, 0x08
    Push(c, 0x83AD18u);  // 005D2FAF push 0x83AD18
    Push(c, c.ecx);  // 005D2FB4 push ecx
    c.ecx = R32(0x921EBCu);  // 005D2FB5 mov ecx, [0x00921EBC]
    c.edx = R32(c.ecx + 0x8D4u);  // 005D2FBB mov edx, [ecx+0x8D4]
    c.eax = c.esp;  // 005D2FC1 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005D2FC3 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 005D2FC7 mov [eax], edx
    CallAt(c, 0x0011E750, 0x005D2FCE);  // 005D2FC9 call 0x0011E750
    c.eax = R32(0x921EBCu);  // 005D2FCE mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005D2FD3 add esp, 0x08
    if (c.eax != c.ebx) {  // 005D2FD8 jz 0x005D2FDF
        c.ecx = c.eax + 0x4u;  // 005D2FDA lea ecx, [eax+0x04]
        goto loc_005D2FE1;  // 005D2FDD jmp 0x005D2FE1
    }
    c.ecx = 0u;  // 005D2FDF xor ecx, ecx
loc_005D2FE1:
    c.eax = 0x1A5D99A1u;  // 005D2FE1 mov eax, 0x1A5D99A1
    Push(c, c.eax);  // 005D2FE6 push eax
    Push(c, c.ecx);  // 005D2FE7 push ecx
    c.ecx = R32(c.ecx);  // 005D2FE8 mov ecx, [ecx]
    c.eax = c.esp;  // 005D2FEA mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005D2FEC mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 005D2FF0 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005D2FF7);  // 005D2FF2 call 0x0011E570
    c.edx = R32(0x921EBCu);  // 005D2FF7 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x8D4u);  // 005D2FFD mov eax, [edx+0x8D4]
    Push(c, c.eax);  // 005D3003 push eax
    CallAt(c, R32(0x922540u), 0x005D300A);  // 005D3004 call [0x00922540]
    c.eax = R32(c.esp + 0x38u);  // 005D300A mov eax, [esp+0x38]
    c.esp = c.esp + 0xCu;  // 005D300E add esp, 0x0C
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 005D3013 mov dword ptr [esp+0x20], 0xFFFFFFFF
    if (ua != ub) {  // 005D301B jz 0x005D3026
        Push(c, c.eax);  // 005D301D push eax
        CallAt(c, 0x002F5E10, 0x005D3023);  // 005D301E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005D3023 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x18u);  // 005D3026 mov ecx, [esp+0x18]
    c.esi = Pop(c);  // 005D302A pop esi
    W32(c.fs_base, c.ecx);  // 005D302B mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005D3032 pop ebx
    c.esp = c.esp + 0x1Cu;  // 005D3033 add esp, 0x1C
    return Ret(c);  // 005D3036 ret
}

// BroLvl_gela_Event8TankWayBack_WaitTill_5E6950 (005E6950): a piece of BroLvl_gela_Event8TankWayBack (+0xBC0); the texts SQD_BLO_INA_02_Incoming, SQD_HAW_INA_01_FindCover, SQD_BLO_MVT_01_GetTheLead, SQD_HAW_SIT_03_BehindTheW, sometimes, event11_wave3_infantry, quick11, start; calls Scr_WaitTill, ScriptString_FromText, ScriptString_Release, Scr_Wait, Scr_StartThread_ent_str_str_i_str_str_PROLOGUE, ScrValue_GetString22D8, ScriptString_Equals, BroLvl_gela_WaitTillLoop_5BAEC0; the script interface's 0x92220C, 0x922928, 0x92216C, 0x922230, 0x9221A4; an SEH frame
void BroLvl_gela_Event8TankWayBack_WaitTill_5E6950(X86Context& c) {
    c.eax = R32(c.fs_base);  // 005E6950 mov eax, fs:[0x00000000]
    c.ecx = R32(0x921EBCu);  // 005E6956 mov ecx, [0x00921EBC]
    Push(c, 0xFFFFFFFFu);  // 005E695C push 0xFFFFFFFF
    Push(c, 0x3519E2u);  // 005E695E push 0x3519E2
    Push(c, c.eax);  // 005E6963 push eax
    W32(c.fs_base, c.esp);  // 005E6964 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 005E696B sub esp, 0x10
    Push(c, c.ebx);  // 005E696E push ebx
    Push(c, c.ebp);  // 005E696F push ebp
    Push(c, c.esi);  // 005E6970 push esi
    Push(c, c.edi);  // 005E6971 push edi
    c.edi = 0u;  // 005E6972 xor edi, edi
    if (c.ecx != c.edi) {  // 005E6976 jz 0x005E697D
        c.ecx = c.ecx + 0x4u;  // 005E6978 add ecx, 0x04
        goto loc_005E697F;  // 005E697B jmp 0x005E697F
    }
    c.ecx = 0u;  // 005E697D xor ecx, ecx
loc_005E697F:
    c.eax = 0x1DA5DB7Eu;  // 005E697F mov eax, 0x1DA5DB7E
    Push(c, c.eax);  // 005E6984 push eax
    Push(c, c.ecx);  // 005E6985 push ecx
    c.ecx = R32(c.ecx);  // 005E6986 mov ecx, [ecx]
    c.eax = c.esp;  // 005E6988 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005E698A mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 005E698E mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005E6995);  // 005E6990 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005E6995 add esp, 0x08
    Push(c, 0x7F599Cu);  // 005E6998 push 0x7F599C
    c.ecx = c.esp + 0x14u;  // 005E699D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005E69A6);  // 005E69A1 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005E69A6 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x848u);  // 005E69AC mov eax, [edx+0x848]
    Push(c, c.edi);  // 005E69B2 push edi
    Push(c, c.edi);  // 005E69B3 push edi
    c.ecx = c.esp + 0x18u;  // 005E69B4 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005E69B8 push ecx
    Push(c, c.eax);  // 005E69B9 push eax
    W32(c.esp + 0x38u, c.edi);  // 005E69BA mov [esp+0x38], edi
    CallAt(c, R32(0x92220Cu), 0x005E69C4);  // 005E69BE call [0x0092220C]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 005E69C4 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 005E69C7 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005E69CA lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.ebp);  // 005E69CE mov [esp+0x28], ebp
    CallAt(c, 0x0011D640, 0x005E69D7);  // 005E69D2 call 0x0011D640
    Push(c, 0x40000000u);  // 005E69D7 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x005E69E1);  // 005E69DC call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005E69E1 add esp, 0x04
    Push(c, 0x8089CCu);  // 005E69E4 push 0x8089CC
    c.ecx = c.esp + 0x14u;  // 005E69E9 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005E69F2);  // 005E69ED call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005E69F2 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x864u);  // 005E69F8 mov eax, [edx+0x864]
    Push(c, c.edi);  // 005E69FE push edi
    Push(c, c.edi);  // 005E69FF push edi
    c.ecx = c.esp + 0x18u;  // 005E6A00 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005E6A04 push ecx
    Push(c, c.eax);  // 005E6A05 push eax
    W32(c.esp + 0x38u, 0x1u);  // 005E6A06 mov dword ptr [esp+0x38], 0x01
    CallAt(c, R32(0x92220Cu), 0x005E6A14);  // 005E6A0E call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005E6A14 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005E6A17 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.ebp);  // 005E6A1B mov [esp+0x28], ebp
    CallAt(c, 0x0011D640, 0x005E6A24);  // 005E6A1F call 0x0011D640
    Push(c, 0x40000000u);  // 005E6A24 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x005E6A2E);  // 005E6A29 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005E6A2E add esp, 0x04
    Push(c, 0x7F5964u);  // 005E6A31 push 0x7F5964
    c.ecx = c.esp + 0x14u;  // 005E6A36 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005E6A3F);  // 005E6A3A call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005E6A3F mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x848u);  // 005E6A45 mov eax, [edx+0x848]
    Push(c, c.edi);  // 005E6A4B push edi
    Push(c, c.edi);  // 005E6A4C push edi
    c.ecx = c.esp + 0x18u;  // 005E6A4D lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005E6A51 push ecx
    Push(c, c.eax);  // 005E6A52 push eax
    W32(c.esp + 0x38u, 0x2u);  // 005E6A53 mov dword ptr [esp+0x38], 0x02
    CallAt(c, R32(0x92220Cu), 0x005E6A61);  // 005E6A5B call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005E6A61 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005E6A64 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.ebp);  // 005E6A68 mov [esp+0x28], ebp
    CallAt(c, 0x0011D640, 0x005E6A71);  // 005E6A6C call 0x0011D640
    Push(c, 0x40000000u);  // 005E6A71 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x005E6A7B);  // 005E6A76 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005E6A7B add esp, 0x04
    Push(c, 0x8095D0u);  // 005E6A7E push 0x8095D0
    c.ecx = c.esp + 0x14u;  // 005E6A83 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005E6A8C);  // 005E6A87 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005E6A8C mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x864u);  // 005E6A92 mov eax, [edx+0x864]
    Push(c, c.edi);  // 005E6A98 push edi
    Push(c, c.edi);  // 005E6A99 push edi
    c.ecx = c.esp + 0x18u;  // 005E6A9A lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, 0x3u);  // 005E6A9E mov dword ptr [esp+0x30], 0x03
    Push(c, c.ecx);  // 005E6AA6 push ecx
    Push(c, c.eax);  // 005E6AA7 push eax
    CallAt(c, R32(0x92220Cu), 0x005E6AAE);  // 005E6AA8 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005E6AAE add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005E6AB1 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.ebp);  // 005E6AB5 mov [esp+0x28], ebp
    CallAt(c, 0x0011D640, 0x005E6ABE);  // 005E6AB9 call 0x0011D640
    Push(c, 0x3FC00000u);  // 005E6ABE push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x005E6AC8);  // 005E6AC3 call 0x0011E4F0
    c.eax = R32(0x921EBCu);  // 005E6AC8 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005E6ACD add esp, 0x04
    if (c.eax != c.edi) {  // 005E6AD2 jz 0x005E6AD7
        c.edi = c.eax + 0x4u;  // 005E6AD4 lea edi, [eax+0x04]
    }
    Push(c, 0x7F5CD0u);  // 005E6AD7 push 0x7F5CD0
    c.ecx = c.esp + 0x18u;  // 005E6ADC lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005E6AE5);  // 005E6AE0 call 0x0011EB50
    c.esi = c.eax;  // 005E6AE5 mov esi, eax
    c.ebx = 0x4u;  // 005E6AE7 mov ebx, 0x04
    Push(c, 0x80C7C0u);  // 005E6AEC push 0x80C7C0
    c.ecx = c.esp + 0x14u;  // 005E6AF1 lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, c.ebx);  // 005E6AF5 mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x005E6AFE);  // 005E6AF9 call 0x0011EB50
    c.edx = R32(c.edi);  // 005E6AFE mov edx, [edi]
    Push(c, c.esi);  // 005E6B00 push esi
    Push(c, 0x922E90u);  // 005E6B01 push 0x922E90
    Push(c, 0x922EBCu);  // 005E6B06 push 0x922EBC
    Push(c, 0x922E90u);  // 005E6B0B push 0x922E90
    Push(c, c.eax);  // 005E6B10 push eax
    Push(c, c.ecx);  // 005E6B11 push ecx
    c.eax = c.esp;  // 005E6B12 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 005E6B14 mov [esp+0x34], esp
    Push(c, 0x159530u);  // 005E6B18 push 0x159530
    Push(c, 0x0u);  // 005E6B1D push 0x00
    Push(c, 0x0u);  // 005E6B1F push 0x00
    Push(c, 0x0u);  // 005E6B21 push 0x00
    Push(c, 0x0u);  // 005E6B23 push 0x00
    W8(c.esp + 0x54u, uint8_t(0x5u));  // 005E6B25 mov byte ptr [esp+0x54], 0x05
    W32(c.eax, c.edx);  // 005E6B2A mov [eax], edx
    CallAt(c, 0x0045AF50, 0x005E6B31);  // 005E6B2C call 0x0045AF50
    c.esp = c.esp + 0x2Cu;  // 005E6B31 add esp, 0x2C
    c.ecx = c.esp + 0x10u;  // 005E6B34 lea ecx, [esp+0x10]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 005E6B38 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x005E6B41);  // 005E6B3C call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 005E6B41 lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, c.ebp);  // 005E6B45 mov [esp+0x28], ebp
    CallAt(c, 0x0011D640, 0x005E6B4E);  // 005E6B49 call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005E6B4E mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005E6B55 jz 0x005E6B5B
        c.eax = c.eax + c.ebx;  // 005E6B57 add eax, ebx
        goto loc_005E6B5D;  // 005E6B59 jmp 0x005E6B5D
    }
    c.eax = 0u;  // 005E6B5B xor eax, eax
loc_005E6B5D:
    c.esi = R32(c.eax);  // 005E6B5D mov esi, [eax]
    Push(c, 0xCu);  // 005E6B5F push 0x0C
    CallAt(c, R32(0x922928u), 0x005E6B67);  // 005E6B61 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005E6B67 add esp, 0x04
    if (c.eax != 0) {  // 005E6B6C jz 0x005E6B80
        W32(c.eax, 0x7F5BA0u);  // 005E6B6E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5B9D70u);  // 005E6B74 mov dword ptr [eax+0x04], 0x5B9D70
        W32(c.eax + 0x8u, c.esi);  // 005E6B7B mov [eax+0x08], esi
        goto loc_005E6B82;  // 005E6B7E jmp 0x005E6B82
    }
    c.eax = 0u;  // 005E6B80 xor eax, eax
loc_005E6B82:
    Push(c, 0x0u);  // 005E6B82 push 0x00
    Push(c, c.eax);  // 005E6B84 push eax
    Push(c, c.esi);  // 005E6B85 push esi
    Push(c, 0x0u);  // 005E6B86 push 0x00
    Push(c, 0x0u);  // 005E6B88 push 0x00
    Push(c, 0x0u);  // 005E6B8A push 0x00
    CallAt(c, R32(0x92216Cu), 0x005E6B92);  // 005E6B8C call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005E6B92 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005E6B97 add esp, 0x18
    if (c.eax != 0) {  // 005E6B9C jz 0x005E6BA3
        c.eax = c.eax + 0x4u;  // 005E6B9E add eax, 0x04
        goto loc_005E6BA5;  // 005E6BA1 jmp 0x005E6BA5
    }
    c.eax = 0u;  // 005E6BA3 xor eax, eax
loc_005E6BA5:
    c.esi = R32(c.eax);  // 005E6BA5 mov esi, [eax]
    Push(c, 0xCu);  // 005E6BA7 push 0x0C
    CallAt(c, R32(0x922928u), 0x005E6BAF);  // 005E6BA9 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005E6BAF add esp, 0x04
    if (c.eax != 0) {  // 005E6BB4 jz 0x005E6BC8
        W32(c.eax, 0x7F5BA0u);  // 005E6BB6 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5B9E90u);  // 005E6BBC mov dword ptr [eax+0x04], 0x5B9E90
        W32(c.eax + 0x8u, c.esi);  // 005E6BC3 mov [eax+0x08], esi
        goto loc_005E6BCA;  // 005E6BC6 jmp 0x005E6BCA
    }
    c.eax = 0u;  // 005E6BC8 xor eax, eax
loc_005E6BCA:
    Push(c, 0x0u);  // 005E6BCA push 0x00
    Push(c, c.eax);  // 005E6BCC push eax
    Push(c, c.esi);  // 005E6BCD push esi
    Push(c, 0x0u);  // 005E6BCE push 0x00
    Push(c, 0x0u);  // 005E6BD0 push 0x00
    Push(c, 0x0u);  // 005E6BD2 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005E6BDA);  // 005E6BD4 call [0x0092216C]
    c.eax = c.esp + 0x2Cu;  // 005E6BDA lea eax, [esp+0x2C]
    Push(c, 0x80C7A0u);  // 005E6BDE push 0x80C7A0
    Push(c, c.eax);  // 005E6BE3 push eax
    CallAt(c, 0x0011A6B0, 0x005E6BE9);  // 005E6BE4 call 0x0011A6B0
    Push(c, 0x82C0E0u);  // 005E6BE9 push 0x82C0E0
    Push(c, c.eax);  // 005E6BEE push eax
    W32(c.esp + 0x50u, 0x6u);  // 005E6BEF mov dword ptr [esp+0x50], 0x06
    CallAt(c, 0x0011D7C0, 0x005E6BFC);  // 005E6BF7 call 0x0011D7C0
    c.esp = c.esp + 0x28u;  // 005E6BFC add esp, 0x28
    c.ecx = c.esp + 0x14u;  // 005E6BFF lea ecx, [esp+0x14]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 005E6C03 mov bl, al
    W32(c.esp + 0x28u, c.ebp);  // 005E6C05 mov [esp+0x28], ebp
    CallAt(c, 0x0011D640, 0x005E6C0E);  // 005E6C09 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 005E6C10 jz 0x005E6C2E
        Push(c, 0x411E6666u);  // 005E6C12 push 0x411E6666
        CallAt(c, R32(0x922230u), 0x005E6C1D);  // 005E6C17 call [0x00922230]
        { uint32_t ea = (uint32_t)(0x83ECE8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005E6C1D fadd [0x0083ECE8]
        FstpF(c, c.esp);  // 005E6C23 fstp [esp]
        CallAt(c, 0x0011E4F0, 0x005E6C2B);  // 005E6C26 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 005E6C2B add esp, 0x04
    }
    c.ecx = c.esp + 0x14u;  // 005E6C2E lea ecx, [esp+0x14]
    Push(c, 0x80C7A0u);  // 005E6C32 push 0x80C7A0
    Push(c, c.ecx);  // 005E6C37 push ecx
    CallAt(c, 0x0011A6B0, 0x005E6C3D);  // 005E6C38 call 0x0011A6B0
    Push(c, 0x82E098u);  // 005E6C3D push 0x82E098
    Push(c, c.eax);  // 005E6C42 push eax
    W32(c.esp + 0x38u, 0x7u);  // 005E6C43 mov dword ptr [esp+0x38], 0x07
    CallAt(c, 0x0011D7C0, 0x005E6C50);  // 005E6C4B call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 005E6C50 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 005E6C53 lea ecx, [esp+0x14]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 005E6C57 mov bl, al
    W32(c.esp + 0x28u, c.ebp);  // 005E6C59 mov [esp+0x28], ebp
    CallAt(c, 0x0011D640, 0x005E6C62);  // 005E6C5D call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_005E6CB2;  // 005E6C64 jz 0x005E6CB2
    Push(c, 0x40BCCCCDu);  // 005E6C66 push 0x40BCCCCD
    CallAt(c, R32(0x922230u), 0x005E6C71);  // 005E6C6B call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EBC4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005E6C71 fadd [0x0083EBC4]
    FstpF(c, c.esp);  // 005E6C77 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005E6C7F);  // 005E6C7A call 0x0011E4F0
    c.eax = R32(0x921EBCu);  // 005E6C7F mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005E6C84 add esp, 0x04
    if (c.eax != 0) {  // 005E6C89 jz 0x005E6C90
        c.ecx = c.eax + 0x4u;  // 005E6C8B lea ecx, [eax+0x04]
        goto loc_005E6C92;  // 005E6C8E jmp 0x005E6C92
    }
    c.ecx = 0u;  // 005E6C90 xor ecx, ecx
loc_005E6C92:
    Push(c, c.ecx);  // 005E6C92 push ecx
    c.eax = c.esp;  // 005E6C93 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005E6C95 mov [esp+0x20], esp
    W32(c.eax, 0x5u);  // 005E6C99 mov dword ptr [eax], 0x05
    c.edx = R32(c.ecx);  // 005E6C9F mov edx, [ecx]
    Push(c, c.ecx);  // 005E6CA1 push ecx
    c.eax = c.esp;  // 005E6CA2 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 005E6CA4 mov [esp+0x24], esp
    W32(c.eax, c.edx);  // 005E6CA8 mov [eax], edx
    CallAt(c, 0x005BAEC0, 0x005E6CAF);  // 005E6CAA call 0x005BAEC0
    c.esp = c.esp + 0x8u;  // 005E6CAF add esp, 0x08
loc_005E6CB2:
    c.eax = R32(0x921EBCu);  // 005E6CB2 mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005E6CB9 jz 0x005E6CC0
        c.eax = c.eax + 0x4u;  // 005E6CBB add eax, 0x04
        goto loc_005E6CC2;  // 005E6CBE jmp 0x005E6CC2
    }
    c.eax = 0u;  // 005E6CC0 xor eax, eax
loc_005E6CC2:
    c.esi = R32(c.eax);  // 005E6CC2 mov esi, [eax]
    Push(c, 0xCu);  // 005E6CC4 push 0x0C
    CallAt(c, R32(0x922928u), 0x005E6CCC);  // 005E6CC6 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005E6CCC add esp, 0x04
    if (c.eax != 0) {  // 005E6CD1 jz 0x005E6CE5
        W32(c.eax, 0x7F5BA0u);  // 005E6CD3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5E1620u);  // 005E6CD9 mov dword ptr [eax+0x04], 0x5E1620
        W32(c.eax + 0x8u, c.esi);  // 005E6CE0 mov [eax+0x08], esi
        goto loc_005E6CE7;  // 005E6CE3 jmp 0x005E6CE7
    }
    c.eax = 0u;  // 005E6CE5 xor eax, eax
loc_005E6CE7:
    Push(c, 0x0u);  // 005E6CE7 push 0x00
    Push(c, c.eax);  // 005E6CE9 push eax
    Push(c, c.esi);  // 005E6CEA push esi
    Push(c, 0x0u);  // 005E6CEB push 0x00
    Push(c, 0x0u);  // 005E6CED push 0x00
    Push(c, 0x0u);  // 005E6CEF push 0x00
    CallAt(c, R32(0x92216Cu), 0x005E6CF7);  // 005E6CF1 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005E6CF7 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005E6CFC add esp, 0x18
    if (c.eax != 0) {  // 005E6D01 jz 0x005E6D08
        c.eax = c.eax + 0x4u;  // 005E6D03 add eax, 0x04
        goto loc_005E6D0A;  // 005E6D06 jmp 0x005E6D0A
    }
    c.eax = 0u;  // 005E6D08 xor eax, eax
loc_005E6D0A:
    c.eax = R32(c.eax);  // 005E6D0A mov eax, [eax]
    Push(c, 0x57D4C598u);  // 005E6D0C push 0x57D4C598
    Push(c, c.eax);  // 005E6D11 push eax
    CallAt(c, R32(0x9221A4u), 0x005E6D18);  // 005E6D12 call [0x009221A4]
    c.eax = c.esp + 0x1Cu;  // 005E6D18 lea eax, [esp+0x1C]
    Push(c, 0x80C7A0u);  // 005E6D1C push 0x80C7A0
    Push(c, c.eax);  // 005E6D21 push eax
    CallAt(c, 0x0011A6B0, 0x005E6D27);  // 005E6D22 call 0x0011A6B0
    Push(c, 0x82C0E0u);  // 005E6D27 push 0x82C0E0
    Push(c, c.eax);  // 005E6D2C push eax
    W32(c.esp + 0x40u, 0x8u);  // 005E6D2D mov dword ptr [esp+0x40], 0x08
    CallAt(c, 0x0011D7C0, 0x005E6D3A);  // 005E6D35 call 0x0011D7C0
    c.esp = c.esp + 0x18u;  // 005E6D3A add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 005E6D3D lea ecx, [esp+0x14]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 005E6D41 mov bl, al
    W32(c.esp + 0x28u, c.ebp);  // 005E6D43 mov [esp+0x28], ebp
    CallAt(c, 0x0011D640, 0x005E6D4C);  // 005E6D47 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 005E6D4E jz 0x005E6D6C
        Push(c, 0x411E6666u);  // 005E6D50 push 0x411E6666
        CallAt(c, R32(0x922230u), 0x005E6D5B);  // 005E6D55 call [0x00922230]
        { uint32_t ea = (uint32_t)(0x83ECE8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005E6D5B fadd [0x0083ECE8]
        FstpF(c, c.esp);  // 005E6D61 fstp [esp]
        CallAt(c, 0x0011E4F0, 0x005E6D69);  // 005E6D64 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 005E6D69 add esp, 0x04
    }
    c.ecx = c.esp + 0x18u;  // 005E6D6C lea ecx, [esp+0x18]
    Push(c, 0x80C7A0u);  // 005E6D70 push 0x80C7A0
    Push(c, c.ecx);  // 005E6D75 push ecx
    CallAt(c, 0x0011A6B0, 0x005E6D7B);  // 005E6D76 call 0x0011A6B0
    Push(c, 0x82E098u);  // 005E6D7B push 0x82E098
    Push(c, c.eax);  // 005E6D80 push eax
    W32(c.esp + 0x38u, 0x9u);  // 005E6D81 mov dword ptr [esp+0x38], 0x09
    CallAt(c, 0x0011D7C0, 0x005E6D8E);  // 005E6D89 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 005E6D8E add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 005E6D91 lea ecx, [esp+0x18]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 005E6D95 mov bl, al
    W32(c.esp + 0x28u, c.ebp);  // 005E6D97 mov [esp+0x28], ebp
    CallAt(c, 0x0011D640, 0x005E6DA0);  // 005E6D9B call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 005E6DA2 jz 0x005E6DC0
        Push(c, 0x411E6666u);  // 005E6DA4 push 0x411E6666
        CallAt(c, R32(0x922230u), 0x005E6DAF);  // 005E6DA9 call [0x00922230]
        { uint32_t ea = (uint32_t)(0x83EF1Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005E6DAF fadd [0x0083EF1C]
        FstpF(c, c.esp);  // 005E6DB5 fstp [esp]
        CallAt(c, 0x0011E4F0, 0x005E6DBD);  // 005E6DB8 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 005E6DBD add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x20u);  // 005E6DC0 mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 005E6DC4 pop edi
    c.esi = Pop(c);  // 005E6DC5 pop esi
    c.ebp = Pop(c);  // 005E6DC6 pop ebp
    W32(c.fs_base, c.ecx);  // 005E6DC7 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005E6DCE pop ebx
    c.esp = c.esp + 0x1Cu;  // 005E6DCF add esp, 0x1C
    return Ret(c);  // 005E6DD2 ret
}

// BroLvl_gela_Event0Cruisers_WaitFramesLoop_5E9170 (005E9170): the texts stop mortars, stop c47s, delete cruisers, ent_event0_cruisers, pos_event0_cruiser; calls Scr_HashName, Scr_WaitFrames, BroLvl_gela_Event0WaterMortars, BroLvl_gela_Event2Mortars, ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, Scr_Wait, Scr_Free; the script interface's 0x9221A4, 0x922928, 0x92216C, 0x922B20, 0x922794; a loop; an SEH frame
void BroLvl_gela_Event0Cruisers_WaitFramesLoop_5E9170(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 005E9170 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005E9176 push 0xFFFFFFFF
    Push(c, 0x351C05u);  // 005E9178 push 0x351C05
    Push(c, c.eax);  // 005E917D push eax
    c.eax = R32(0x921EBCu);  // 005E917E mov eax, [0x00921EBC]
    W32(c.fs_base, c.esp);  // 005E9183 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 005E918A sub esp, 0x40
    Push(c, c.ebx);  // 005E918D push ebx
    Push(c, c.ebp);  // 005E918E push ebp
    c.ebp = 0u;  // 005E918F xor ebp, ebp
    ua = c.eax; ub = c.ebp;
    Push(c, c.esi);  // 005E9193 push esi
    Push(c, c.edi);  // 005E9194 push edi
    if (ua != ub) {  // 005E9195 jz 0x005E919C
        c.esi = c.eax + 0x4u;  // 005E9197 lea esi, [eax+0x04]
        goto loc_005E919E;  // 005E919A jmp 0x005E919E
    }
    c.esi = 0u;  // 005E919C xor esi, esi
loc_005E919E:
    c.eax = c.esp + 0x10u;  // 005E919E lea eax, [esp+0x10]
    Push(c, 0x808EE4u);  // 005E91A2 push 0x808EE4
    Push(c, c.eax);  // 005E91A7 push eax
    CallAt(c, 0x0011D890, 0x005E91AD);  // 005E91A8 call 0x0011D890
    c.eax = R32(c.eax);  // 005E91AD mov eax, [eax]
    c.ecx = R32(c.esi);  // 005E91AF mov ecx, [esi]
    Push(c, c.eax);  // 005E91B1 push eax
    Push(c, c.ecx);  // 005E91B2 push ecx
    CallAt(c, R32(0x9221A4u), 0x005E91B9);  // 005E91B3 call [0x009221A4]
    Push(c, c.ebp);  // 005E91B9 push ebp
    CallAt(c, 0x0011E540, 0x005E91BF);  // 005E91BA call 0x0011E540
    LoadSS(c, 0, R32(0x83EB5Cu));  // 005E91BF movss xmm0, dword ptr [0x0083EB5C]
    c.esp = c.esp + 0x10u;  // 005E91C7 add esp, 0x10
    c.eax = c.esp;  // 005E91CA mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005E91CC mov [esp+0x14], esp
    W32(c.eax, c.xmm[0].u[0]);  // 005E91D0 movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EB98u));  // 005E91D4 movss xmm0, dword ptr [0x0083EB98]
    Push(c, c.ecx);  // 005E91DC push ecx
    c.eax = c.esp;  // 005E91DD mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005E91DF mov [esp+0x18], esp
    W32(c.eax, c.xmm[0].u[0]);  // 005E91E3 movss [eax], xmm0
    CallAt(c, 0x005E7720, 0x005E91EC);  // 005E91E7 call 0x005E7720
    LoadSS(c, 0, R32(0x83EAF4u));  // 005E91EC movss xmm0, dword ptr [0x0083EAF4]
    c.esp = c.esp + 0x4u;  // 005E91F4 add esp, 0x04
    c.eax = c.esp;  // 005E91F7 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005E91F9 mov [esp+0x14], esp
    W32(c.eax, c.xmm[0].u[0]);  // 005E91FD movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EB24u));  // 005E9201 movss xmm0, dword ptr [0x0083EB24]
    Push(c, c.ecx);  // 005E9209 push ecx
    c.eax = c.esp;  // 005E920A mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005E920C mov [esp+0x18], esp
    W32(c.eax, c.xmm[0].u[0]);  // 005E9210 movss [eax], xmm0
    CallAt(c, 0x005E7A60, 0x005E9219);  // 005E9214 call 0x005E7A60
    LoadSS(c, 0, R32(0x83EB98u));  // 005E9219 movss xmm0, dword ptr [0x0083EB98]
    c.esp = c.esp + 0x4u;  // 005E9221 add esp, 0x04
    c.eax = c.esp;  // 005E9224 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005E9226 mov [esp+0x14], esp
    W32(c.eax, c.xmm[0].u[0]);  // 005E922A movss [eax], xmm0
    LoadSS(c, 0, R32(0x83ECE8u));  // 005E922E movss xmm0, dword ptr [0x0083ECE8]
    Push(c, c.ecx);  // 005E9236 push ecx
    c.eax = c.esp;  // 005E9237 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005E9239 mov [esp+0x18], esp
    W32(c.eax, c.xmm[0].u[0]);  // 005E923D movss [eax], xmm0
    CallAt(c, 0x005E7D80, 0x005E9246);  // 005E9241 call 0x005E7D80
    c.eax = R32(0x921EBCu);  // 005E9246 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005E924B add esp, 0x08
    if (c.eax != c.ebp) {  // 005E9250 jz 0x005E9257
        c.esi = c.eax + 0x4u;  // 005E9252 lea esi, [eax+0x04]
        goto loc_005E9259;  // 005E9255 jmp 0x005E9259
    }
    c.esi = 0u;  // 005E9257 xor esi, esi
loc_005E9259:
    c.ecx = c.esp + 0x10u;  // 005E9259 lea ecx, [esp+0x10]
    Push(c, 0x808D10u);  // 005E925D push 0x808D10
    Push(c, c.ecx);  // 005E9262 push ecx
    CallAt(c, 0x0011D890, 0x005E9268);  // 005E9263 call 0x0011D890
    c.eax = R32(c.eax);  // 005E9268 mov eax, [eax]
    c.ecx = R32(c.esi);  // 005E926A mov ecx, [esi]
    Push(c, c.eax);  // 005E926C push eax
    Push(c, c.ecx);  // 005E926D push ecx
    CallAt(c, R32(0x9221A4u), 0x005E9274);  // 005E926E call [0x009221A4]
    Push(c, c.ebp);  // 005E9274 push ebp
    CallAt(c, 0x0011E540, 0x005E927A);  // 005E9275 call 0x0011E540
    c.eax = R32(0x921EBCu);  // 005E927A mov eax, [0x00921EBC]
    c.esp = c.esp + 0x14u;  // 005E927F add esp, 0x14
    if (c.eax != c.ebp) {  // 005E9284 jz 0x005E928B
        c.eax = c.eax + 0x4u;  // 005E9286 add eax, 0x04
        goto loc_005E928D;  // 005E9289 jmp 0x005E928D
    }
    c.eax = 0u;  // 005E928B xor eax, eax
loc_005E928D:
    LoadSS(c, 0, R32(0x83EEF8u));  // 005E928D movss xmm0, dword ptr [0x0083EEF8]
    c.esi = R32(c.eax);  // 005E9295 mov esi, [eax]
    Push(c, 0x18u);  // 005E9297 push 0x18
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005E9299 movss [esp+0x14], xmm0
    CallAt(c, R32(0x922928u), 0x005E92A5);  // 005E929F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005E92A5 add esp, 0x04
    if (c.eax != c.ebp) {  // 005E92AA jz 0x005E92D3
        c.edx = R32(c.esp + 0x10u);  // 005E92AC mov edx, [esp+0x10]
        W32(c.eax, 0x8023D4u);  // 005E92B0 mov dword ptr [eax], 0x8023D4
        W32(c.eax + 0x4u, 0x5D6C00u);  // 005E92B6 mov dword ptr [eax+0x04], 0x5D6C00
        W32(c.eax + 0x8u, c.esi);  // 005E92BD mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x5u);  // 005E92C0 mov dword ptr [eax+0x0C], 0x05
        W32(c.eax + 0x10u, 0x9u);  // 005E92C7 mov dword ptr [eax+0x10], 0x09
        W32(c.eax + 0x14u, c.edx);  // 005E92CE mov [eax+0x14], edx
        goto loc_005E92D5;  // 005E92D1 jmp 0x005E92D5
    }
    c.eax = 0u;  // 005E92D3 xor eax, eax
loc_005E92D5:
    Push(c, c.ebp);  // 005E92D5 push ebp
    Push(c, c.eax);  // 005E92D6 push eax
    Push(c, c.esi);  // 005E92D7 push esi
    Push(c, c.ebp);  // 005E92D8 push ebp
    Push(c, c.ebp);  // 005E92D9 push ebp
    Push(c, c.ebp);  // 005E92DA push ebp
    CallAt(c, R32(0x92216Cu), 0x005E92E1);  // 005E92DB call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005E92E1 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005E92E6 add esp, 0x18
    if (c.eax != c.ebp) {  // 005E92EB jz 0x005E92F2
        c.esi = c.eax + 0x4u;  // 005E92ED lea esi, [eax+0x04]
        goto loc_005E92F4;  // 005E92F0 jmp 0x005E92F4
    }
    c.esi = 0u;  // 005E92F2 xor esi, esi
loc_005E92F4:
    c.eax = c.esp + 0x10u;  // 005E92F4 lea eax, [esp+0x10]
    Push(c, 0x808D1Cu);  // 005E92F8 push 0x808D1C
    Push(c, c.eax);  // 005E92FD push eax
    CallAt(c, 0x0011D890, 0x005E9303);  // 005E92FE call 0x0011D890
    c.eax = R32(c.eax);  // 005E9303 mov eax, [eax]
    c.ecx = R32(c.esi);  // 005E9305 mov ecx, [esi]
    Push(c, c.eax);  // 005E9307 push eax
    Push(c, c.ecx);  // 005E9308 push ecx
    CallAt(c, R32(0x9221A4u), 0x005E930F);  // 005E9309 call [0x009221A4]
    Push(c, c.ebp);  // 005E930F push ebp
    CallAt(c, 0x0011E540, 0x005E9315);  // 005E9310 call 0x0011E540
    c.esp = c.esp + 0x14u;  // 005E9315 add esp, 0x14
    W32(c.esp + 0x20u, c.ebp);  // 005E9318 mov [esp+0x20], ebp
    W32(c.esp + 0x24u, c.ebp);  // 005E931C mov [esp+0x24], ebp
    W32(c.esp + 0x28u, c.ebp);  // 005E9320 mov [esp+0x28], ebp
    W32(c.esp + 0x58u, c.ebp);  // 005E9324 mov [esp+0x58], ebp
    W32(c.esp + 0x2Cu, c.ebp);  // 005E9328 mov [esp+0x2C], ebp
    W32(c.esp + 0x30u, c.ebp);  // 005E932C mov [esp+0x30], ebp
    W32(c.esp + 0x34u, c.ebp);  // 005E9330 mov [esp+0x34], ebp
    LoadSS(c, 0, R32(0x922EB8u));  // 005E9334 movss xmm0, dword ptr [0x00922EB8]
    c.ebx = 0x1u;  // 005E933C mov ebx, 0x01
    Push(c, 0x80A3C0u);  // 005E9341 push 0x80A3C0
    c.ecx = c.esp + 0x14u;  // 005E9346 lea ecx, [esp+0x14]
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 005E934A mov byte ptr [esp+0x5C], bl
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 005E934E movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 005E9354 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 005E935A movss [esp+0x20], xmm0
    CallAt(c, 0x0011EB50, 0x005E9365);  // 005E9360 call 0x0011EB50
    Push(c, c.ebp);  // 005E9365 push ebp
    c.ecx = c.esp + 0x24u;  // 005E9366 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 005E936A push ecx
    c.eax = 0x2D36ED4Eu;  // 005E936B mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005E9370 push eax
    c.edx = c.esp + 0x1Cu;  // 005E9371 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005E9375 push edx
    W8(c.esp + 0x68u, uint8_t(0x2u));  // 005E9376 mov byte ptr [esp+0x68], 0x02
    CallAt(c, 0x0011F5D0, 0x005E9380);  // 005E937B call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005E9380 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005E9383 lea ecx, [esp+0x10]
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 005E9387 mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011D640, 0x005E9390);  // 005E938B call 0x0011D640
    Push(c, 0x80A3F0u);  // 005E9390 push 0x80A3F0
    c.ecx = c.esp + 0x14u;  // 005E9395 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005E939E);  // 005E9399 call 0x0011EB50
    Push(c, c.ebp);  // 005E939E push ebp
    c.ecx = c.esp + 0x30u;  // 005E939F lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 005E93A3 push ecx
    c.eax = 0x2D36ED4Eu;  // 005E93A4 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005E93A9 push eax
    c.edx = c.esp + 0x1Cu;  // 005E93AA lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005E93AE push edx
    W8(c.esp + 0x68u, uint8_t(0x3u));  // 005E93AF mov byte ptr [esp+0x68], 0x03
    CallAt(c, 0x0011F5D0, 0x005E93B9);  // 005E93B4 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005E93B9 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005E93BC lea ecx, [esp+0x10]
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 005E93C0 mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011D640, 0x005E93C9);  // 005E93C4 call 0x0011D640
    c.ecx = R32(c.esp + 0x28u);  // 005E93C9 mov ecx, [esp+0x28]
    c.eax = 0u;  // 005E93CD xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 005E93D1 setnle al
    if (c.eax == c.ebp) goto loc_005E9530;  // 005E93D6 jz 0x005E9530
    c.edi = 0u;  // 005E93DC xor edi, edi
    c.esi = c.ebx;  // 005E93DE mov esi, ebx
loc_005E93E0:
    c.ebx = c.esi - 0x1u;  // 005E93E0 lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 005E93E5 jnb 0x005E93EF
        c.eax = R32(c.esp + 0x20u);  // 005E93E7 mov eax, [esp+0x20]
        c.eax = c.eax + c.edi;  // 005E93EB add eax, edi
        goto loc_005E9404;  // 005E93ED jmp 0x005E9404
    }
    c.ecx = c.esi + 0x3u;  // 005E93EF lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005E93F2 push ecx
    Push(c, c.esi);  // 005E93F3 push esi
    c.ecx = c.esp + 0x28u;  // 005E93F4 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x005E93FD);  // 005E93F8 call 0x00015A90
    c.edx = R32(c.esp + 0x20u);  // 005E93FD mov edx, [esp+0x20]
    c.eax = c.edi + c.edx * 1;  // 005E9401 lea eax, [edi+edx*1]
loc_005E9404:
    c.eax = R32(c.eax);  // 005E9404 mov eax, [eax]
    Push(c, c.eax);  // 005E9406 push eax
    c.ecx = c.esp + 0x3Cu;  // 005E9407 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 005E940B push ecx
    CallAt(c, R32(0x922B20u), 0x005E9412);  // 005E940C call [0x00922B20]
    c.edx = R32(c.eax);  // 005E9412 mov edx, [eax]
    W32(c.esp + 0x1Cu, c.edx);  // 005E9414 mov [esp+0x1C], edx
    c.ecx = R32(c.eax + 0x4u);  // 005E9418 mov ecx, [eax+0x04]
    W32(c.esp + 0x20u, c.ecx);  // 005E941B mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x8u);  // 005E941F mov edx, [eax+0x08]
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 005E9422 movss xmm0, dword ptr [esp+0x20]
    c.eax = R32(c.esp + 0x30u);  // 005E9428 mov eax, [esp+0x30]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x8016ECu));  // 005E942C addss xmm0, [0x008016EC]
    c.esp = c.esp + 0x8u;  // 005E9434 add esp, 0x08
    ua = c.ebx; ub = c.eax;
    W32(c.esp + 0x1Cu, c.edx);  // 005E9439 mov [esp+0x1C], edx
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 005E943D movss [esp+0x18], xmm0
    if (ua < ub) {  // 005E9443 jnb 0x005E944D
        c.eax = R32(c.esp + 0x20u);  // 005E9445 mov eax, [esp+0x20]
        c.eax = c.eax + c.edi;  // 005E9449 add eax, edi
        goto loc_005E9462;  // 005E944B jmp 0x005E9462
    }
    c.ecx = c.esi + 0x3u;  // 005E944D lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005E9450 push ecx
    Push(c, c.esi);  // 005E9451 push esi
    c.ecx = c.esp + 0x28u;  // 005E9452 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x005E945B);  // 005E9456 call 0x00015A90
    c.edx = R32(c.esp + 0x20u);  // 005E945B mov edx, [esp+0x20]
    c.eax = c.edi + c.edx * 1;  // 005E945F lea eax, [edi+edx*1]
loc_005E9462:
    c.eax = R32(c.eax);  // 005E9462 mov eax, [eax]
    Push(c, c.ebp);  // 005E9464 push ebp
    Push(c, c.ebp);  // 005E9465 push ebp
    Push(c, 0x3D4CCCCDu);  // 005E9466 push 0x3D4CCCCD
    c.ecx = c.esp + 0x20u;  // 005E946B lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005E946F push ecx
    Push(c, c.eax);  // 005E9470 push eax
    CallAt(c, R32(0x922794u), 0x005E9477);  // 005E9471 call [0x00922794]
    c.eax = R32(c.esp + 0x48u);  // 005E9477 mov eax, [esp+0x48]
    c.esp = c.esp + 0x14u;  // 005E947B add esp, 0x14
    if (c.ebx < c.eax) {  // 005E9480 jnb 0x005E948B
        c.edx = R32(c.esp + 0x2Cu);  // 005E9482 mov edx, [esp+0x2C]
        c.eax = c.edi + c.edx * 1;  // 005E9486 lea eax, [edi+edx*1]
        goto loc_005E94A0;  // 005E9489 jmp 0x005E94A0
    }
    c.eax = c.esi + 0x3u;  // 005E948B lea eax, [esi+0x03]
    Push(c, c.eax);  // 005E948E push eax
    Push(c, c.esi);  // 005E948F push esi
    c.ecx = c.esp + 0x34u;  // 005E9490 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x005E9499);  // 005E9494 call 0x00015A90
    c.ecx = R32(c.esp + 0x2Cu);  // 005E9499 mov ecx, [esp+0x2C]
    c.eax = c.edi + c.ecx * 1;  // 005E949D lea eax, [edi+ecx*1]
loc_005E94A0:
    c.edx = R32(c.eax);  // 005E94A0 mov edx, [eax]
    Push(c, c.edx);  // 005E94A2 push edx
    c.eax = c.esp + 0x48u;  // 005E94A3 lea eax, [esp+0x48]
    Push(c, c.eax);  // 005E94A7 push eax
    CallAt(c, R32(0x922B20u), 0x005E94AE);  // 005E94A8 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005E94AE mov ecx, [eax]
    W32(c.esp + 0x1Cu, c.ecx);  // 005E94B0 mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x4u);  // 005E94B4 mov edx, [eax+0x04]
    W32(c.esp + 0x20u, c.edx);  // 005E94B7 mov [esp+0x20], edx
    c.eax = R32(c.eax + 0x8u);  // 005E94BB mov eax, [eax+0x08]
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 005E94BE movss xmm0, dword ptr [esp+0x20]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x8016ECu));  // 005E94C4 addss xmm0, [0x008016EC]
    W32(c.esp + 0x24u, c.eax);  // 005E94CC mov [esp+0x24], eax
    c.eax = R32(c.esp + 0x3Cu);  // 005E94D0 mov eax, [esp+0x3C]
    c.esp = c.esp + 0x8u;  // 005E94D4 add esp, 0x08
    ua = c.ebx; ub = c.eax;
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 005E94D9 movss [esp+0x18], xmm0
    if (ua < ub) {  // 005E94DF jnb 0x005E94EA
        c.ecx = R32(c.esp + 0x2Cu);  // 005E94E1 mov ecx, [esp+0x2C]
        c.eax = c.edi + c.ecx * 1;  // 005E94E5 lea eax, [edi+ecx*1]
        goto loc_005E94FE;  // 005E94E8 jmp 0x005E94FE
    }
    c.edx = c.esi + 0x3u;  // 005E94EA lea edx, [esi+0x03]
    Push(c, c.edx);  // 005E94ED push edx
    Push(c, c.esi);  // 005E94EE push esi
    c.ecx = c.esp + 0x34u;  // 005E94EF lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x005E94F8);  // 005E94F3 call 0x00015A90
    c.eax = R32(c.esp + 0x2Cu);  // 005E94F8 mov eax, [esp+0x2C]
    c.eax = c.eax + c.edi;  // 005E94FC add eax, edi
loc_005E94FE:
    c.eax = R32(c.eax);  // 005E94FE mov eax, [eax]
    Push(c, c.ebp);  // 005E9500 push ebp
    Push(c, c.ebp);  // 005E9501 push ebp
    Push(c, 0x3D4CCCCDu);  // 005E9502 push 0x3D4CCCCD
    c.ecx = c.esp + 0x20u;  // 005E9507 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005E950B push ecx
    Push(c, c.eax);  // 005E950C push eax
    CallAt(c, R32(0x922794u), 0x005E9513);  // 005E950D call [0x00922794]
    c.ecx = R32(c.esp + 0x3Cu);  // 005E9513 mov ecx, [esp+0x3C]
    c.esp = c.esp + 0x14u;  // 005E9517 add esp, 0x14
    c.esi = c.esi + 1u;  // 005E951A inc esi
    c.eax = 0u;  // 005E951B xor eax, eax
    c.edi = c.edi + 0x4u;  // 005E951D add edi, 0x04
    c.edx = c.esi - 0x1u;  // 005E9520 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 005E9525 setl al
    if (c.eax != c.ebp) goto loc_005E93E0;  // 005E952A jnz 0x005E93E0
loc_005E9530:
    Push(c, 0x3D4CCCCDu);  // 005E9530 push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x005E953A);  // 005E9535 call 0x0011E4F0
    c.eax = R32(0x921EBCu);  // 005E953A mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005E953F add esp, 0x04
    if (c.eax != c.ebp) {  // 005E9544 jz 0x005E954B
        c.eax = c.eax + 0x4u;  // 005E9546 add eax, 0x04
        goto loc_005E954D;  // 005E9549 jmp 0x005E954D
    }
    c.eax = 0u;  // 005E954B xor eax, eax
loc_005E954D:
    c.esi = R32(c.eax);  // 005E954D mov esi, [eax]
    Push(c, 0xCu);  // 005E954F push 0x0C
    CallAt(c, R32(0x922928u), 0x005E9557);  // 005E9551 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005E9557 add esp, 0x04
    if (c.eax != c.ebp) {  // 005E955C jz 0x005E9570
        W32(c.eax, 0x7F5BA0u);  // 005E955E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5D8F90u);  // 005E9564 mov dword ptr [eax+0x04], 0x5D8F90
        W32(c.eax + 0x8u, c.esi);  // 005E956B mov [eax+0x08], esi
        goto loc_005E9572;  // 005E956E jmp 0x005E9572
    }
    c.eax = 0u;  // 005E9570 xor eax, eax
loc_005E9572:
    Push(c, c.ebp);  // 005E9572 push ebp
    Push(c, c.eax);  // 005E9573 push eax
    Push(c, c.esi);  // 005E9574 push esi
    Push(c, c.ebp);  // 005E9575 push ebp
    Push(c, c.ebp);  // 005E9576 push ebp
    Push(c, c.ebp);  // 005E9577 push ebp
    CallAt(c, R32(0x92216Cu), 0x005E957E);  // 005E9578 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005E957E mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005E9583 add esp, 0x18
    if (c.eax != c.ebp) {  // 005E9588 jz 0x005E958F
        c.eax = c.eax + 0x4u;  // 005E958A add eax, 0x04
        goto loc_005E9591;  // 005E958D jmp 0x005E9591
    }
    c.eax = 0u;  // 005E958F xor eax, eax
loc_005E9591:
    c.esi = R32(c.eax);  // 005E9591 mov esi, [eax]
    Push(c, 0xCu);  // 005E9593 push 0x0C
    CallAt(c, R32(0x922928u), 0x005E959B);  // 005E9595 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005E959B add esp, 0x04
    if (c.eax != c.ebp) {  // 005E95A0 jz 0x005E95B4
        W32(c.eax, 0x7F5BA0u);  // 005E95A2 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5D95D0u);  // 005E95A8 mov dword ptr [eax+0x04], 0x5D95D0
        W32(c.eax + 0x8u, c.esi);  // 005E95AF mov [eax+0x08], esi
        goto loc_005E95B6;  // 005E95B2 jmp 0x005E95B6
    }
    c.eax = 0u;  // 005E95B4 xor eax, eax
loc_005E95B6:
    Push(c, c.ebp);  // 005E95B6 push ebp
    Push(c, c.eax);  // 005E95B7 push eax
    Push(c, c.esi);  // 005E95B8 push esi
    Push(c, c.ebp);  // 005E95B9 push ebp
    Push(c, c.ebp);  // 005E95BA push ebp
    Push(c, c.ebp);  // 005E95BB push ebp
    CallAt(c, R32(0x92216Cu), 0x005E95C2);  // 005E95BC call [0x0092216C]
    c.eax = R32(c.esp + 0x44u);  // 005E95C2 mov eax, [esp+0x44]
    c.esp = c.esp + 0x18u;  // 005E95C6 add esp, 0x18
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x58u, uint8_t(0x0u));  // 005E95CB mov byte ptr [esp+0x58], 0x00
    if (ua != ub) {  // 005E95D0 jz 0x005E95DB
        Push(c, c.eax);  // 005E95D2 push eax
        CallAt(c, 0x002F5E10, 0x005E95D8);  // 005E95D3 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005E95D8 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x20u);  // 005E95DB mov eax, [esp+0x20]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 005E95E1 mov dword ptr [esp+0x58], 0xFFFFFFFF
    if (ua != ub) {  // 005E95E9 jz 0x005E95F4
        Push(c, c.eax);  // 005E95EB push eax
        CallAt(c, 0x002F5E10, 0x005E95F1);  // 005E95EC call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005E95F1 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x50u);  // 005E95F4 mov ecx, [esp+0x50]
    c.edi = Pop(c);  // 005E95F8 pop edi
    c.esi = Pop(c);  // 005E95F9 pop esi
    c.ebp = Pop(c);  // 005E95FA pop ebp
    W32(c.fs_base, c.ecx);  // 005E95FB mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005E9602 pop ebx
    c.esp = c.esp + 0x4Cu;  // 005E9603 add esp, 0x4C
    return Ret(c);  // 005E9606 ret
}

// BroLvl_gela_TillmanDialogue_WaitLoop_5F5D70 (005F5D70): the texts targetname, tillman_dialogue1, tillman, goal, gela_zone01, gela_zone02, gela_zone03, gela_zone04, gela_zone05, gela_zone06, gela_zone07, gela_zone08, gela_zone09, gela_zone13, gela_zone14, gela_zone15, gela_zone16, gela_zone18, gela_zone19, gela_dyn_vehicles3, gela_Char_end, c_82ndInf_Lod1_col, GEL_E11L03_COL_GoodToSeeY, GEL_E11L05_COL_WellYoureA; calls ScriptString_FromText, ScriptString_Release, ScriptString_Copy, Scr_Wait, Scr_WaitFrames, ScrWait_NotifyName, BroLvl_gela_FindZone_GameApi_SetFloat34AndBump, BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800, ScriptString_FromRep, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, BroLvl_oran_Scr_WaitTillOutputStr_ORAN_WaitTill_4B14F0; the script interface's 0x9221CC, 0x922DF4, 0x922C44, 0x922D4C, 0x922688, 0x922B20, 0x922524, 0x922268, 0x9221A4, 0x922494, 0x922548, 0x922BA0, 0x9224C0, 0x92220C; a loop; an SEH frame
void BroLvl_gela_TillmanDialogue_WaitLoop_5F5D70(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 005F5D70 push 0xFFFFFFFF
    Push(c, 0x3525CCu);  // 005F5D72 push 0x3525CC
    c.eax = R32(c.fs_base);  // 005F5D77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005F5D7D push eax
    W32(c.fs_base, c.esp);  // 005F5D7E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x48u;  // 005F5D85 sub esp, 0x48
    Push(c, c.ebx);  // 005F5D88 push ebx
    Push(c, c.esi);  // 005F5D89 push esi
    Push(c, 0x82DDA8u);  // 005F5D8A push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 005F5D8F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005F5D98);  // 005F5D93 call 0x0011EB50
    Push(c, 0x80D470u);  // 005F5D98 push 0x80D470
    c.ecx = c.esp + 0x10u;  // 005F5D9D lea ecx, [esp+0x10]
    W32(c.esp + 0x5Cu, 0x0u);  // 005F5DA1 mov dword ptr [esp+0x5C], 0x00
    CallAt(c, 0x0011EB50, 0x005F5DAE);  // 005F5DA9 call 0x0011EB50
    Push(c, 0x0u);  // 005F5DAE push 0x00
    Push(c, 0x0u);  // 005F5DB0 push 0x00
    c.eax = c.esp + 0x18u;  // 005F5DB2 lea eax, [esp+0x18]
    Push(c, c.eax);  // 005F5DB6 push eax
    c.ecx = c.esp + 0x18u;  // 005F5DB7 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005F5DBB push ecx
    W8(c.esp + 0x68u, uint8_t(0x1u));  // 005F5DBC mov byte ptr [esp+0x68], 0x01
    CallAt(c, R32(0x9221CCu), 0x005F5DC7);  // 005F5DC1 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 005F5DC7 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x1Cu, c.eax);  // 005F5DCD mov [esp+0x1C], eax
    if (ua == ub) {  // 005F5DD1 jnz 0x005F5DDB
        W32(c.esp + 0x1Cu, 0x0u);  // 005F5DD3 mov dword ptr [esp+0x1C], 0x00
    }
    c.ecx = c.esp + 0xCu;  // 005F5DDB lea ecx, [esp+0x0C]
    W8(c.esp + 0x58u, uint8_t(0x0u));  // 005F5DDF mov byte ptr [esp+0x58], 0x00
    CallAt(c, 0x0011D640, 0x005F5DE9);  // 005F5DE4 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 005F5DE9 lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 005F5DED mov dword ptr [esp+0x58], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005F5DFA);  // 005F5DF5 call 0x0011D640
    c.edx = R32(0x921EBCu);  // 005F5DFA mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x844u);  // 005F5E00 mov eax, [edx+0x844]
    Push(c, 0x41200000u);  // 005F5E06 push 0x41200000
    Push(c, c.eax);  // 005F5E0B push eax
    CallAt(c, R32(0x922DF4u), 0x005F5E12);  // 005F5E0C call [0x00922DF4]
    c.esp = c.esp + 0x8u;  // 005F5E12 add esp, 0x08
    Push(c, 0x80A108u);  // 005F5E15 push 0x80A108
    c.ecx = c.esp + 0x14u;  // 005F5E1A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005F5E23);  // 005F5E1E call 0x0011EB50
    c.esi = R32(0x921EBCu);  // 005F5E23 mov esi, [0x00921EBC]
    Push(c, c.ecx);  // 005F5E29 push ecx
    c.edx = c.esp + 0x14u;  // 005F5E2A lea edx, [esp+0x14]
    c.ecx = c.esp;  // 005F5E2E mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 005F5E30 mov [esp+0x10], esp
    Push(c, c.edx);  // 005F5E34 push edx
    W32(c.esp + 0x60u, 0x2u);  // 005F5E35 mov dword ptr [esp+0x60], 0x02
    c.esi = c.esi + 0x844u;  // 005F5E3D add esi, 0x844
    CallAt(c, 0x0011D5E0, 0x005F5E48);  // 005F5E43 call 0x0011D5E0
    c.eax = R32(c.esi);  // 005F5E48 mov eax, [esi]
    Push(c, c.eax);  // 005F5E4A push eax
    CallAt(c, R32(0x922C44u), 0x005F5E51);  // 005F5E4B call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 005F5E51 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 005F5E54 lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 005F5E58 mov dword ptr [esp+0x58], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005F5E65);  // 005F5E60 call 0x0011D640
    Push(c, 0x40A00000u);  // 005F5E65 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x005F5E6F);  // 005F5E6A call 0x0011E4F0
    c.ecx = R32(0x921EBCu);  // 005F5E6F mov ecx, [0x00921EBC]
    c.edx = R32(c.ecx + 0x844u);  // 005F5E75 mov edx, [ecx+0x844]
    Push(c, 0x1u);  // 005F5E7B push 0x01
    Push(c, c.edx);  // 005F5E7D push edx
    CallAt(c, R32(0x922D4Cu), 0x005F5E84);  // 005F5E7E call [0x00922D4C]
    Push(c, 0x1u);  // 005F5E84 push 0x01
    CallAt(c, 0x0011E540, 0x005F5E8B);  // 005F5E86 call 0x0011E540
    c.eax = R32(0x921EBCu);  // 005F5E8B mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x844u);  // 005F5E90 mov eax, [eax+0x844]
    c.ecx = c.esp + 0x2Cu;  // 005F5E96 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 005F5E9A push ecx
    Push(c, c.eax);  // 005F5E9B push eax
    CallAt(c, R32(0x922688u), 0x005F5EA2);  // 005F5E9C call [0x00922688]
    c.edx = R32(0x921EBCu);  // 005F5EA2 mov edx, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005F5EA8 add esp, 0x18
    Push(c, 0x83AD18u);  // 005F5EAB push 0x83AD18
    Push(c, c.ecx);  // 005F5EB0 push ecx
    c.ecx = R32(c.edx + 0x844u);  // 005F5EB1 mov ecx, [edx+0x844]
    c.eax = c.esp;  // 005F5EB7 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005F5EB9 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 005F5EBD mov [eax], ecx
    CallAt(c, 0x0011E750, 0x005F5EC4);  // 005F5EBF call 0x0011E750
    c.edx = R32(0x921EBCu);  // 005F5EC4 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x844u);  // 005F5ECA mov eax, [edx+0x844]
    Push(c, c.eax);  // 005F5ED0 push eax
    c.ecx = c.esp + 0x50u;  // 005F5ED1 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 005F5ED5 push ecx
    CallAt(c, R32(0x922B20u), 0x005F5EDC);  // 005F5ED6 call [0x00922B20]
    c.edx = R32(c.eax);  // 005F5EDC mov edx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 005F5EDE movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x3Cu, c.edx);  // 005F5EE6 mov [esp+0x3C], edx
    c.ecx = R32(c.eax + 0x4u);  // 005F5EEA mov ecx, [eax+0x04]
    W32(c.esp + 0x40u, c.ecx);  // 005F5EED mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x8u);  // 005F5EF1 mov edx, [eax+0x08]
    c.eax = R32(0x921EBCu);  // 005F5EF4 mov eax, [0x00921EBC]
    c.ecx = c.esp + 0x20u;  // 005F5EF9 lea ecx, [esp+0x20]
    W32(c.esp + 0x44u, c.edx);  // 005F5EFD mov [esp+0x44], edx
    c.eax = R32(c.eax + 0x7F8u);  // 005F5F01 mov eax, [eax+0x7F8]
    Push(c, c.ecx);  // 005F5F07 push ecx
    Push(c, c.eax);  // 005F5F08 push eax
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005F5F09 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005F5F0F movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005F5F15 movss [esp+0x30], xmm0
    CallAt(c, R32(0x922524u), 0x005F5F21);  // 005F5F1B call [0x00922524]
    c.edx = R32(c.esp + 0x28u);  // 005F5F21 mov edx, [esp+0x28]
    c.eax = R32(c.esp + 0x2Cu);  // 005F5F25 mov eax, [esp+0x2C]
    W32(c.esp + 0x50u, c.edx);  // 005F5F29 mov [esp+0x50], edx
    c.ecx = R32(c.esp + 0x30u);  // 005F5F2D mov ecx, [esp+0x30]
    c.edx = c.esp + 0x44u;  // 005F5F31 lea edx, [esp+0x44]
    W32(c.esp + 0x54u, c.eax);  // 005F5F35 mov [esp+0x54], eax
    Push(c, c.edx);  // 005F5F39 push edx
    c.eax = c.esp + 0x54u;  // 005F5F3A lea eax, [esp+0x54]
    Push(c, c.eax);  // 005F5F3E push eax
    W32(c.esp + 0x60u, c.ecx);  // 005F5F3F mov [esp+0x60], ecx
    CallAt(c, R32(0x922268u), 0x005F5F49);  // 005F5F43 call [0x00922268]
    x87_push(c, double(F(0x83ED9Cu)));  // 005F5F49 fld [0x0083ED9C]
    c.esp = c.esp + 0x20u;  // 005F5F4F add esp, 0x20
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 005F5F52 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 005F5F54 fstp st0
    if (da > db) goto loc_005F6003;  // 005F5F56 jnbe 0x005F6003
    c.esp = c.esp;  // 005F5F5C lea esp, [esp]
loc_005F5F60:
    Push(c, 0x3F800000u);  // 005F5F60 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x005F5F6A);  // 005F5F65 call 0x0011E4F0
    c.ecx = R32(0x921EBCu);  // 005F5F6A mov ecx, [0x00921EBC]
    c.edx = R32(c.ecx + 0x844u);  // 005F5F70 mov edx, [ecx+0x844]
    Push(c, c.edx);  // 005F5F76 push edx
    c.eax = c.esp + 0x4Cu;  // 005F5F77 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 005F5F7B push eax
    CallAt(c, R32(0x922B20u), 0x005F5F82);  // 005F5F7C call [0x00922B20]
    c.ecx = R32(c.eax);  // 005F5F82 mov ecx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 005F5F84 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x38u, c.ecx);  // 005F5F8C mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 005F5F90 mov edx, [eax+0x04]
    c.ecx = R32(0x921EBCu);  // 005F5F93 mov ecx, [0x00921EBC]
    W32(c.esp + 0x3Cu, c.edx);  // 005F5F99 mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 005F5F9D mov eax, [eax+0x08]
    c.edx = c.esp + 0x1Cu;  // 005F5FA0 lea edx, [esp+0x1C]
    W32(c.esp + 0x40u, c.eax);  // 005F5FA4 mov [esp+0x40], eax
    c.eax = R32(c.ecx + 0x7F8u);  // 005F5FA8 mov eax, [ecx+0x7F8]
    Push(c, c.edx);  // 005F5FAE push edx
    Push(c, c.eax);  // 005F5FAF push eax
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005F5FB0 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005F5FB6 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005F5FBC movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922524u), 0x005F5FC8);  // 005F5FC2 call [0x00922524]
    c.eax = R32(c.esp + 0x24u);  // 005F5FC8 mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x28u);  // 005F5FCC mov ecx, [esp+0x28]
    c.edx = R32(c.esp + 0x2Cu);  // 005F5FD0 mov edx, [esp+0x2C]
    W32(c.esp + 0x4Cu, c.eax);  // 005F5FD4 mov [esp+0x4C], eax
    c.eax = c.esp + 0x40u;  // 005F5FD8 lea eax, [esp+0x40]
    W32(c.esp + 0x50u, c.ecx);  // 005F5FDC mov [esp+0x50], ecx
    Push(c, c.eax);  // 005F5FE0 push eax
    c.ecx = c.esp + 0x50u;  // 005F5FE1 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 005F5FE5 push ecx
    W32(c.esp + 0x5Cu, c.edx);  // 005F5FE6 mov [esp+0x5C], edx
    CallAt(c, R32(0x922268u), 0x005F5FF0);  // 005F5FEA call [0x00922268]
    x87_push(c, double(F(0x83ED9Cu)));  // 005F5FF0 fld [0x0083ED9C]
    c.esp = c.esp + 0x1Cu;  // 005F5FF6 add esp, 0x1C
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 005F5FF9 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 005F5FFB fstp st0
    if (!(da > db)) goto loc_005F5F60;  // 005F5FFD jbe 0x005F5F60
loc_005F6003:
    Push(c, 0x3F800000u);  // 005F6003 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x005F600D);  // 005F6008 call 0x0011E4F0
    c.eax = R32(0x921EBCu);  // 005F600D mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005F6012 add esp, 0x04
    if (c.eax != 0) {  // 005F6017 jz 0x005F601E
        c.eax = c.eax + 0x4u;  // 005F6019 add eax, 0x04
        goto loc_005F6020;  // 005F601C jmp 0x005F6020
    }
    c.eax = 0u;  // 005F601E xor eax, eax
loc_005F6020:
    c.eax = R32(c.eax);  // 005F6020 mov eax, [eax]
    Push(c, 0xA8BB9B45u);  // 005F6022 push 0xA8BB9B45
    Push(c, c.eax);  // 005F6027 push eax
    CallAt(c, R32(0x9221A4u), 0x005F602E);  // 005F6028 call [0x009221A4]
    c.esp = c.esp + 0x4u;  // 005F602E add esp, 0x04
    c.ecx = c.esp;  // 005F6031 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005F6033 mov [esp+0x14], esp
    Push(c, 0x80BBA0u);  // 005F6037 push 0x80BBA0
    CallAt(c, 0x0011EB50, 0x005F6041);  // 005F603C call 0x0011EB50
    CallAt(c, 0x005BD860, 0x005F6046);  // 005F6041 call 0x005BD860
    c.ecx = c.esp;  // 005F6046 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005F6048 mov [esp+0x14], esp
    Push(c, 0x80B920u);  // 005F604C push 0x80B920
    CallAt(c, 0x0011EB50, 0x005F6056);  // 005F6051 call 0x0011EB50
    CallAt(c, 0x005BD860, 0x005F605B);  // 005F6056 call 0x005BD860
    c.ecx = c.esp;  // 005F605B mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005F605D mov [esp+0x14], esp
    Push(c, 0x80BDA8u);  // 005F6061 push 0x80BDA8
    CallAt(c, 0x0011EB50, 0x005F606B);  // 005F6066 call 0x0011EB50
    CallAt(c, 0x005BD860, 0x005F6070);  // 005F606B call 0x005BD860
    c.ecx = c.esp;  // 005F6070 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005F6072 mov [esp+0x14], esp
    Push(c, 0x80BBACu);  // 005F6076 push 0x80BBAC
    CallAt(c, 0x0011EB50, 0x005F6080);  // 005F607B call 0x0011EB50
    CallAt(c, 0x005BD860, 0x005F6085);  // 005F6080 call 0x005BD860
    c.ecx = c.esp;  // 005F6085 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005F6087 mov [esp+0x14], esp
    Push(c, 0x80BD9Cu);  // 005F608B push 0x80BD9C
    CallAt(c, 0x0011EB50, 0x005F6095);  // 005F6090 call 0x0011EB50
    CallAt(c, 0x005BD860, 0x005F609A);  // 005F6095 call 0x005BD860
    c.ecx = c.esp;  // 005F609A mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005F609C mov [esp+0x14], esp
    Push(c, 0x80BCE0u);  // 005F60A0 push 0x80BCE0
    CallAt(c, 0x0011EB50, 0x005F60AA);  // 005F60A5 call 0x0011EB50
    CallAt(c, 0x005BD860, 0x005F60AF);  // 005F60AA call 0x005BD860
    c.ecx = c.esp;  // 005F60AF mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005F60B1 mov [esp+0x14], esp
    Push(c, 0x80BCD4u);  // 005F60B5 push 0x80BCD4
    CallAt(c, 0x0011EB50, 0x005F60BF);  // 005F60BA call 0x0011EB50
    CallAt(c, 0x005BD860, 0x005F60C4);  // 005F60BF call 0x005BD860
    c.ecx = c.esp;  // 005F60C4 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005F60C6 mov [esp+0x14], esp
    Push(c, 0x808FC4u);  // 005F60CA push 0x808FC4
    CallAt(c, 0x0011EB50, 0x005F60D4);  // 005F60CF call 0x0011EB50
    CallAt(c, 0x005BD860, 0x005F60D9);  // 005F60D4 call 0x005BD860
    c.ecx = c.esp;  // 005F60D9 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005F60DB mov [esp+0x14], esp
    Push(c, 0x8091F4u);  // 005F60DF push 0x8091F4
    CallAt(c, 0x0011EB50, 0x005F60E9);  // 005F60E4 call 0x0011EB50
    CallAt(c, 0x005BD860, 0x005F60EE);  // 005F60E9 call 0x005BD860
    c.ecx = c.esp;  // 005F60EE mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005F60F0 mov [esp+0x14], esp
    Push(c, 0x8091E8u);  // 005F60F4 push 0x8091E8
    CallAt(c, 0x0011EB50, 0x005F60FE);  // 005F60F9 call 0x0011EB50
    CallAt(c, 0x005BD860, 0x005F6103);  // 005F60FE call 0x005BD860
    c.ecx = c.esp;  // 005F6103 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005F6105 mov [esp+0x14], esp
    Push(c, 0x8092BCu);  // 005F6109 push 0x8092BC
    CallAt(c, 0x0011EB50, 0x005F6113);  // 005F610E call 0x0011EB50
    CallAt(c, 0x005BD860, 0x005F6118);  // 005F6113 call 0x005BD860
    c.ecx = c.esp;  // 005F6118 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005F611A mov [esp+0x14], esp
    Push(c, 0x809218u);  // 005F611E push 0x809218
    CallAt(c, 0x0011EB50, 0x005F6128);  // 005F6123 call 0x0011EB50
    CallAt(c, 0x005BD860, 0x005F612D);  // 005F6128 call 0x005BD860
    c.ecx = c.esp;  // 005F612D mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005F612F mov [esp+0x14], esp
    Push(c, 0x8091DCu);  // 005F6133 push 0x8091DC
    CallAt(c, 0x0011EB50, 0x005F613D);  // 005F6138 call 0x0011EB50
    CallAt(c, 0x005BD860, 0x005F6142);  // 005F613D call 0x005BD860
    c.ecx = c.esp;  // 005F6142 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005F6144 mov [esp+0x14], esp
    Push(c, 0x8091D0u);  // 005F6148 push 0x8091D0
    CallAt(c, 0x0011EB50, 0x005F6152);  // 005F614D call 0x0011EB50
    CallAt(c, 0x005BD860, 0x005F6157);  // 005F6152 call 0x005BD860
    c.ecx = c.esp;  // 005F6157 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005F6159 mov [esp+0x14], esp
    Push(c, 0x8092B0u);  // 005F615D push 0x8092B0
    CallAt(c, 0x0011EB50, 0x005F6167);  // 005F6162 call 0x0011EB50
    CallAt(c, 0x005BD860, 0x005F616C);  // 005F6167 call 0x005BD860
    c.ecx = c.esp;  // 005F616C mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005F616E mov [esp+0x14], esp
    Push(c, 0x80B56Cu);  // 005F6172 push 0x80B56C
    CallAt(c, 0x0011EB50, 0x005F617C);  // 005F6177 call 0x0011EB50
    CallAt(c, 0x005BD800, 0x005F6181);  // 005F617C call 0x005BD800
    c.ecx = c.esp;  // 005F6181 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005F6183 mov [esp+0x14], esp
    Push(c, 0x80A280u);  // 005F6187 push 0x80A280
    CallAt(c, 0x0011EB50, 0x005F6191);  // 005F618C call 0x0011EB50
    CallAt(c, 0x005BD800, 0x005F6196);  // 005F6191 call 0x005BD800
    c.esp = c.esp + 0x4u;  // 005F6196 add esp, 0x04
    Push(c, 0x0u);  // 005F6199 push 0x00
    c.ecx = c.esp + 0xCu;  // 005F619B lea ecx, [esp+0x0C]
    CallAt(c, 0x0011D5D0, 0x005F61A4);  // 005F619F call 0x0011D5D0
    c.ebx = 0x3u;  // 005F61A4 mov ebx, 0x03
    Push(c, 0x80A280u);  // 005F61A9 push 0x80A280
    c.ecx = c.esp + 0x14u;  // 005F61AE lea ecx, [esp+0x14]
    W32(c.esp + 0x5Cu, c.ebx);  // 005F61B2 mov [esp+0x5C], ebx
    CallAt(c, 0x0011EB50, 0x005F61BB);  // 005F61B6 call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 005F61BB lea edx, [esp+0x10]
    Push(c, c.edx);  // 005F61BF push edx
    W8(c.esp + 0x5Cu, uint8_t(0x4u));  // 005F61C0 mov byte ptr [esp+0x5C], 0x04
    CallAt(c, R32(0x922494u), 0x005F61CB);  // 005F61C5 call [0x00922494]
    c.esp = c.esp + 0x4u;  // 005F61CB add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 005F61CE lea ecx, [esp+0x10]
    c.esi = c.eax;  // 005F61D2 mov esi, eax
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 005F61D4 mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011D640, 0x005F61DD);  // 005F61D8 call 0x0011D640
    Push(c, 0x2u);  // 005F61DD push 0x02
    CallAt(c, 0x0011E540, 0x005F61E4);  // 005F61DF call 0x0011E540
    c.esp = c.esp + 0x4u;  // 005F61E4 add esp, 0x04
    Push(c, 0x80D45Cu);  // 005F61E7 push 0x80D45C
    c.ecx = c.esp + 0x14u;  // 005F61EC lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005F61F5);  // 005F61F0 call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005F61F5 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x844u);  // 005F61FA mov eax, [eax+0x844]
    Push(c, c.esi);  // 005F6200 push esi
    c.ecx = c.esp + 0x14u;  // 005F6201 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005F6205 push ecx
    Push(c, c.eax);  // 005F6206 push eax
    W8(c.esp + 0x64u, uint8_t(0x5u));  // 005F6207 mov byte ptr [esp+0x64], 0x05
    CallAt(c, R32(0x922548u), 0x005F6212);  // 005F620C call [0x00922548]
    c.esp = c.esp + 0xCu;  // 005F6212 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 005F6215 lea ecx, [esp+0x10]
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 005F6219 mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011D640, 0x005F6222);  // 005F621D call 0x0011D640
    Push(c, 0x2u);  // 005F6222 push 0x02
    CallAt(c, 0x0011E540, 0x005F6229);  // 005F6224 call 0x0011E540
    c.ecx = R32(0x921EBCu);  // 005F6229 mov ecx, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005F622F add esp, 0x04
    c.edx = c.esp + 0x20u;  // 005F6232 lea edx, [esp+0x20]
    Push(c, c.edx);  // 005F6236 push edx
    c.ecx = c.ecx + 0x19Cu;  // 005F6237 add ecx, 0x19C
    W32(c.esp + 0x14u, 0x9F4733FBu);  // 005F623D mov dword ptr [esp+0x14], 0x9F4733FB
    W32(c.esp + 0x24u, 0xD4F7B853u);  // 005F6245 mov dword ptr [esp+0x24], 0xD4F7B853
    CallAt(c, 0x004641E0, 0x005F6252);  // 005F624D call 0x004641E0
    c.esi = c.eax;  // 005F6252 mov esi, eax
    c.eax = c.esp + 0x10u;  // 005F6254 lea eax, [esp+0x10]
    Push(c, c.eax);  // 005F6258 push eax
    c.ecx = c.esp + 0x24u;  // 005F6259 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 005F625D push ecx
    c.ecx = c.esi;  // 005F625E mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x005F6265);  // 005F6260 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 005F6265 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x20u);  // 005F6268 mov eax, [esp+0x20]
    if (c.eax == c.ecx) {  // 005F626E jnz 0x005F6293
        c.edx = c.esp + 0x20u;  // 005F6270 lea edx, [esp+0x20]
        Push(c, c.edx);  // 005F6274 push edx
        c.eax = c.esp + 0x14u;  // 005F6275 lea eax, [esp+0x14]
        Push(c, c.eax);  // 005F6279 push eax
        c.ecx = c.esi;  // 005F627A mov ecx, esi
        W32(c.esp + 0x28u, 0x9F4733FBu);  // 005F627C mov dword ptr [esp+0x28], 0x9F4733FB
        W32(c.esp + 0x2Cu, 0x0u);  // 005F6284 mov dword ptr [esp+0x2C], 0x00
        CallAt(c, 0x004608A0, 0x005F6291);  // 005F628C call 0x004608A0
        c.eax = R32(c.eax);  // 005F6291 mov eax, [eax]
    }
    c.ecx = R32(0x8C9830u);  // 005F6293 mov ecx, [0x008C9830]
    W32(c.eax + 0xCu, c.ecx);  // 005F6299 mov [eax+0x0C], ecx
    c.edx = R32(0x921EBCu);  // 005F629C mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x844u);  // 005F62A2 mov eax, [edx+0x844]
    Push(c, c.eax);  // 005F62A8 push eax
    c.ecx = c.esp + 0x48u;  // 005F62A9 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 005F62AD push ecx
    CallAt(c, R32(0x922BA0u), 0x005F62B4);  // 005F62AE call [0x00922BA0]
    c.edx = R32(c.eax);  // 005F62B4 mov edx, [eax]
    W32(c.esp + 0x40u, c.edx);  // 005F62B6 mov [esp+0x40], edx
    c.ecx = R32(c.eax + 0x4u);  // 005F62BA mov ecx, [eax+0x04]
    W32(c.esp + 0x44u, c.ecx);  // 005F62BD mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x8u);  // 005F62C1 mov edx, [eax+0x08]
    c.eax = R32(0x921EBCu);  // 005F62C4 mov eax, [0x00921EBC]
    W32(c.esp + 0x48u, c.edx);  // 005F62C9 mov [esp+0x48], edx
    c.ecx = R32(c.eax + 0x844u);  // 005F62CD mov ecx, [eax+0x844]
    Push(c, c.ecx);  // 005F62D3 push ecx
    c.edx = c.esp + 0x2Cu;  // 005F62D4 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 005F62D8 push edx
    CallAt(c, R32(0x922B20u), 0x005F62DF);  // 005F62D9 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005F62DF mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 005F62E1 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 005F62E5 mov edx, [eax+0x04]
    c.ecx = R32(0x921EBCu);  // 005F62E8 mov ecx, [0x00921EBC]
    W32(c.esp + 0x40u, c.edx);  // 005F62EE mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 005F62F2 mov eax, [eax+0x08]
    c.edx = R32(0x8C9830u);  // 005F62F5 mov edx, [0x008C9830]
    Push(c, c.edx);  // 005F62FB push edx
    W32(c.esp + 0x48u, c.eax);  // 005F62FC mov [esp+0x48], eax
    c.eax = R32(c.ecx + 0x844u);  // 005F6300 mov eax, [ecx+0x844]
    c.ecx = c.esp + 0x4Cu;  // 005F6306 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 005F630A push ecx
    c.edx = c.esp + 0x44u;  // 005F630B lea edx, [esp+0x44]
    Push(c, c.edx);  // 005F630F push edx
    Push(c, 0x3CD7EE2Cu);  // 005F6310 push 0x3CD7EE2C
    Push(c, c.eax);  // 005F6315 push eax
    CallAt(c, R32(0x9224C0u), 0x005F631C);  // 005F6316 call [0x009224C0]
    c.edx = R32(0x921EBCu);  // 005F631C mov edx, [0x00921EBC]
    c.esp = c.esp + 0x24u;  // 005F6322 add esp, 0x24
    c.ecx = c.esp + 0x8u;  // 005F6325 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 005F6329 push ecx
    c.eax = 0x643AA3DEu;  // 005F632A mov eax, 0x643AA3DE
    Push(c, c.eax);  // 005F632F push eax
    Push(c, c.ecx);  // 005F6330 push ecx
    c.ecx = R32(c.edx + 0x844u);  // 005F6331 mov ecx, [edx+0x844]
    c.eax = c.esp;  // 005F6337 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005F6339 mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 005F633D mov [eax], ecx
    CallAt(c, 0x004B14F0, 0x005F6344);  // 005F633F call 0x004B14F0
    c.esp = c.esp + 0xCu;  // 005F6344 add esp, 0x0C
    Push(c, 0x80D440u);  // 005F6347 push 0x80D440
    c.ecx = c.esp + 0x14u;  // 005F634C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005F6355);  // 005F6350 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005F6355 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x7F8u);  // 005F635B mov eax, [edx+0x7F8]
    Push(c, 0x0u);  // 005F6361 push 0x00
    Push(c, 0x0u);  // 005F6363 push 0x00
    c.ecx = c.esp + 0x18u;  // 005F6365 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005F6369 push ecx
    Push(c, c.eax);  // 005F636A push eax
    W8(c.esp + 0x68u, uint8_t(0x6u));  // 005F636B mov byte ptr [esp+0x68], 0x06
    CallAt(c, R32(0x92220Cu), 0x005F6376);  // 005F6370 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005F6376 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005F6379 lea ecx, [esp+0x10]
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 005F637D mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011D640, 0x005F6386);  // 005F6381 call 0x0011D640
    c.edx = c.esp + 0x8u;  // 005F6386 lea edx, [esp+0x08]
    Push(c, c.edx);  // 005F638A push edx
    c.eax = 0x7E3BC5DCu;  // 005F638B mov eax, 0x7E3BC5DC
    Push(c, c.eax);  // 005F6390 push eax
    Push(c, c.ecx);  // 005F6391 push ecx
    c.ecx = R32(0x921EBCu);  // 005F6392 mov ecx, [0x00921EBC]
    c.edx = R32(c.ecx + 0x844u);  // 005F6398 mov edx, [ecx+0x844]
    c.eax = c.esp;  // 005F639E mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005F63A0 mov [esp+0x2C], esp
    W32(c.eax, c.edx);  // 005F63A4 mov [eax], edx
    CallAt(c, 0x004B14F0, 0x005F63AB);  // 005F63A6 call 0x004B14F0
    c.esp = c.esp + 0xCu;  // 005F63AB add esp, 0x0C
    Push(c, 0x80D424u);  // 005F63AE push 0x80D424
    c.ecx = c.esp + 0x24u;  // 005F63B3 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x005F63BC);  // 005F63B7 call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005F63BC mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x7F8u);  // 005F63C1 mov eax, [eax+0x7F8]
    Push(c, 0x0u);  // 005F63C7 push 0x00
    Push(c, 0x0u);  // 005F63C9 push 0x00
    c.ecx = c.esp + 0x28u;  // 005F63CB lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 005F63CF push ecx
    Push(c, c.eax);  // 005F63D0 push eax
    W8(c.esp + 0x68u, uint8_t(0x7u));  // 005F63D1 mov byte ptr [esp+0x68], 0x07
    CallAt(c, R32(0x92220Cu), 0x005F63DC);  // 005F63D6 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005F63DC add esp, 0x10
    c.ecx = c.esp + 0x20u;  // 005F63DF lea ecx, [esp+0x20]
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 005F63E3 mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011D640, 0x005F63EC);  // 005F63E7 call 0x0011D640
    c.edx = R32(0x921EBCu);  // 005F63EC mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x844u);  // 005F63F2 mov eax, [edx+0x844]
    Push(c, 0x0u);  // 005F63F8 push 0x00
    Push(c, c.eax);  // 005F63FA push eax
    CallAt(c, R32(0x922D4Cu), 0x005F6401);  // 005F63FB call [0x00922D4C]
    c.esp = c.esp + 0x8u;  // 005F6401 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 005F6404 lea ecx, [esp+0x08]
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 005F6408 mov dword ptr [esp+0x58], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005F6415);  // 005F6410 call 0x0011D640
    c.ecx = R32(c.esp + 0x50u);  // 005F6415 mov ecx, [esp+0x50]
    c.esi = Pop(c);  // 005F6419 pop esi
    W32(c.fs_base, c.ecx);  // 005F641A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005F6421 pop ebx
    c.esp = c.esp + 0x54u;  // 005F6422 add esp, 0x54
    return Ret(c);  // 005F6425 ret
}

// BroLvl_gela_Event3PillboxB_WaitTillLoop_5F8BC0 (005F8BC0): a piece of BroLvl_gela_Event3PillboxB (+0x7E0); the texts event6_salad2, sometimes, event6_parker_battle, event6_parker_battle_axis_door1, targetname, jl19; calls Scr_WaitTill, ScriptString_FromText, ScriptString_Release, Scr_StartThread_ent_str_str_i_str_str_PROLOGUE, Scr_Wait, BroLvl_gela_WaitTillLoop_5B7DC0, Scr_StartThread_ent_str_PROLOGUE, Scr_GetArgStrings, DynArray_Resize, Scr_Free; the script interface's 0x9222CC, 0x9222D4, 0x9221C4, 0x922928, 0x92216C, 0x922230, 0x9227A8, 0x922574, 0x9221A4, 0x922220, 0x922210, 0x922B20, 0x922558, 0x9221CC, 0x922618, 0x922794; a loop; an SEH frame
void BroLvl_gela_Event3PillboxB_WaitTillLoop_5F8BC0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 005F8BC0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005F8BC6 push 0xFFFFFFFF
    Push(c, 0x35285Fu);  // 005F8BC8 push 0x35285F
    Push(c, c.eax);  // 005F8BCD push eax
    c.eax = R32(0x921EBCu);  // 005F8BCE mov eax, [0x00921EBC]
    W32(c.fs_base, c.esp);  // 005F8BD3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 005F8BDA sub esp, 0x34
    Push(c, c.ebx);  // 005F8BDD push ebx
    Push(c, c.ebp);  // 005F8BDE push ebp
    c.ebp = 0u;  // 005F8BDF xor ebp, ebp
    ua = c.eax; ub = c.ebp;
    Push(c, c.esi);  // 005F8BE3 push esi
    Push(c, c.edi);  // 005F8BE4 push edi
    if (ua != ub) {  // 005F8BE5 jz 0x005F8BEC
        c.ecx = c.eax + 0x4u;  // 005F8BE7 lea ecx, [eax+0x04]
        goto loc_005F8BEE;  // 005F8BEA jmp 0x005F8BEE
    }
    c.ecx = 0u;  // 005F8BEC xor ecx, ecx
loc_005F8BEE:
    c.eax = 0xA4BF3D99u;  // 005F8BEE mov eax, 0xA4BF3D99
    Push(c, c.eax);  // 005F8BF3 push eax
    Push(c, c.ecx);  // 005F8BF4 push ecx
    W32(c.esp + 0x20u, c.esp);  // 005F8BF5 mov [esp+0x20], esp
    c.ecx = R32(c.ecx);  // 005F8BF9 mov ecx, [ecx]
    c.eax = c.esp;  // 005F8BFB mov eax, esp
    W32(c.eax, c.ecx);  // 005F8BFD mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005F8C04);  // 005F8BFF call 0x0011E570
    LoadSS(c, 0, R32(0x80D60Cu));  // 005F8C04 movss xmm0, dword ptr [0x0080D60C]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005F8C0C movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x80D608u));  // 005F8C12 movss xmm0, dword ptr [0x0080D608]
    c.edx = c.esp + 0x34u;  // 005F8C1A lea edx, [esp+0x34]
    Push(c, c.edx);  // 005F8C1E push edx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 005F8C1F movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x83ED10u));  // 005F8C25 movss xmm0, dword ptr [0x0083ED10]
    c.ebx = 0x1u;  // 005F8C2D mov ebx, 0x01
    Push(c, c.ebx);  // 005F8C32 push ebx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005F8C33 movss [esp+0x44], xmm0
    CallAt(c, R32(0x9222CCu), 0x005F8C3F);  // 005F8C39 call [0x009222CC]
    Push(c, c.ebx);  // 005F8C3F push ebx
    CallAt(c, R32(0x9222D4u), 0x005F8C46);  // 005F8C40 call [0x009222D4]
    c.esp = c.esp + 0x14u;  // 005F8C46 add esp, 0x14
    Push(c, 0x80D5F8u);  // 005F8C49 push 0x80D5F8
    c.ecx = c.esp + 0x14u;  // 005F8C4E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005F8C57);  // 005F8C52 call 0x0011EB50
    Push(c, c.ebp);  // 005F8C57 push ebp
    Push(c, c.ebp);  // 005F8C58 push ebp
    Push(c, c.ebp);  // 005F8C59 push ebp
    c.eax = c.esp + 0x1Cu;  // 005F8C5A lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005F8C5E push 0xD786B4C
    Push(c, c.eax);  // 005F8C63 push eax
    W32(c.esp + 0x60u, c.ebp);  // 005F8C64 mov [esp+0x60], ebp
    CallAt(c, R32(0x9221C4u), 0x005F8C6E);  // 005F8C68 call [0x009221C4]
    c.ecx = R32(0x921EBCu);  // 005F8C6E mov ecx, [0x00921EBC]
    W32(c.ecx + 0x8C8u, c.eax);  // 005F8C74 mov [ecx+0x8C8], eax
    c.esp = c.esp + 0x14u;  // 005F8C7A add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005F8C7D lea ecx, [esp+0x10]
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 005F8C81 mov dword ptr [esp+0x4C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005F8C8E);  // 005F8C89 call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005F8C8E mov eax, [0x00921EBC]
    if (c.eax != c.ebp) {  // 005F8C95 jz 0x005F8C9C
        c.edi = c.eax + 0x4u;  // 005F8C97 lea edi, [eax+0x04]
        goto loc_005F8C9E;  // 005F8C9A jmp 0x005F8C9E
    }
    c.edi = 0u;  // 005F8C9C xor edi, edi
loc_005F8C9E:
    Push(c, 0x7F5CD0u);  // 005F8C9E push 0x7F5CD0
    c.ecx = c.esp + 0x14u;  // 005F8CA3 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005F8CAC);  // 005F8CA7 call 0x0011EB50
    c.esi = c.eax;  // 005F8CAC mov esi, eax
    Push(c, 0x80D2A8u);  // 005F8CAE push 0x80D2A8
    c.ecx = c.esp + 0x18u;  // 005F8CB3 lea ecx, [esp+0x18]
    W32(c.esp + 0x50u, c.ebx);  // 005F8CB7 mov [esp+0x50], ebx
    CallAt(c, 0x0011EB50, 0x005F8CC0);  // 005F8CBB call 0x0011EB50
    c.edx = R32(c.edi);  // 005F8CC0 mov edx, [edi]
    Push(c, c.esi);  // 005F8CC2 push esi
    Push(c, 0x922E90u);  // 005F8CC3 push 0x922E90
    Push(c, 0x922EBCu);  // 005F8CC8 push 0x922EBC
    Push(c, 0x922E90u);  // 005F8CCD push 0x922E90
    Push(c, c.eax);  // 005F8CD2 push eax
    Push(c, c.ecx);  // 005F8CD3 push ecx
    c.eax = c.esp;  // 005F8CD4 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 005F8CD6 mov [esp+0x34], esp
    Push(c, 0x159530u);  // 005F8CDA push 0x159530
    Push(c, c.ebp);  // 005F8CDF push ebp
    Push(c, c.ebp);  // 005F8CE0 push ebp
    Push(c, c.ebp);  // 005F8CE1 push ebp
    Push(c, c.ebp);  // 005F8CE2 push ebp
    W8(c.esp + 0x78u, uint8_t(0x2u));  // 005F8CE3 mov byte ptr [esp+0x78], 0x02
    W32(c.eax, c.edx);  // 005F8CE8 mov [eax], edx
    CallAt(c, 0x0045AF50, 0x005F8CEF);  // 005F8CEA call 0x0045AF50
    c.esp = c.esp + 0x2Cu;  // 005F8CEF add esp, 0x2C
    c.ecx = c.esp + 0x14u;  // 005F8CF2 lea ecx, [esp+0x14]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 005F8CF6 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x005F8CFF);  // 005F8CFA call 0x0011D640
    c.edi = c.edi | 0xFFFFFFFFu;  // 005F8CFF or edi, 0xFFFFFFFF
    c.ecx = c.esp + 0x10u;  // 005F8D02 lea ecx, [esp+0x10]
    W32(c.esp + 0x4Cu, c.edi);  // 005F8D06 mov [esp+0x4C], edi
    CallAt(c, 0x0011D640, 0x005F8D0F);  // 005F8D0A call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005F8D0F mov eax, [0x00921EBC]
    if (c.eax != c.ebp) {  // 005F8D16 jz 0x005F8D1D
        c.eax = c.eax + 0x4u;  // 005F8D18 add eax, 0x04
        goto loc_005F8D1F;  // 005F8D1B jmp 0x005F8D1F
    }
    c.eax = 0u;  // 005F8D1D xor eax, eax
loc_005F8D1F:
    c.esi = R32(c.eax);  // 005F8D1F mov esi, [eax]
    Push(c, 0xCu);  // 005F8D21 push 0x0C
    CallAt(c, R32(0x922928u), 0x005F8D29);  // 005F8D23 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005F8D29 add esp, 0x04
    if (c.eax != c.ebp) {  // 005F8D2E jz 0x005F8D42
        W32(c.eax, 0x7F5BA0u);  // 005F8D30 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5F3BB0u);  // 005F8D36 mov dword ptr [eax+0x04], 0x5F3BB0
        W32(c.eax + 0x8u, c.esi);  // 005F8D3D mov [eax+0x08], esi
        goto loc_005F8D44;  // 005F8D40 jmp 0x005F8D44
    }
    c.eax = 0u;  // 005F8D42 xor eax, eax
loc_005F8D44:
    Push(c, c.ebp);  // 005F8D44 push ebp
    Push(c, c.eax);  // 005F8D45 push eax
    Push(c, c.esi);  // 005F8D46 push esi
    Push(c, c.ebp);  // 005F8D47 push ebp
    Push(c, c.ebp);  // 005F8D48 push ebp
    Push(c, c.ebp);  // 005F8D49 push ebp
    CallAt(c, R32(0x92216Cu), 0x005F8D50);  // 005F8D4A call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005F8D50 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005F8D55 add esp, 0x18
    if (c.eax != c.ebp) {  // 005F8D5A jz 0x005F8D61
        c.eax = c.eax + 0x4u;  // 005F8D5C add eax, 0x04
        goto loc_005F8D63;  // 005F8D5F jmp 0x005F8D63
    }
    c.eax = 0u;  // 005F8D61 xor eax, eax
loc_005F8D63:
    c.esi = R32(c.eax);  // 005F8D63 mov esi, [eax]
    Push(c, 0xCu);  // 005F8D65 push 0x0C
    CallAt(c, R32(0x922928u), 0x005F8D6D);  // 005F8D67 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005F8D6D add esp, 0x04
    if (c.eax != c.ebp) {  // 005F8D72 jz 0x005F8D86
        W32(c.eax, 0x7F5BA0u);  // 005F8D74 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5C0770u);  // 005F8D7A mov dword ptr [eax+0x04], 0x5C0770
        W32(c.eax + 0x8u, c.esi);  // 005F8D81 mov [eax+0x08], esi
        goto loc_005F8D88;  // 005F8D84 jmp 0x005F8D88
    }
    c.eax = 0u;  // 005F8D86 xor eax, eax
loc_005F8D88:
    Push(c, c.ebp);  // 005F8D88 push ebp
    Push(c, c.eax);  // 005F8D89 push eax
    Push(c, c.esi);  // 005F8D8A push esi
    Push(c, c.ebp);  // 005F8D8B push ebp
    Push(c, c.ebp);  // 005F8D8C push ebp
    Push(c, c.ebp);  // 005F8D8D push ebp
    CallAt(c, R32(0x92216Cu), 0x005F8D94);  // 005F8D8E call [0x0092216C]
    Push(c, 0x4039999Au);  // 005F8D94 push 0x4039999A
    CallAt(c, R32(0x922230u), 0x005F8D9F);  // 005F8D99 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005F8D9F fadd [0x0083EB20]
    c.esp = c.esp + 0x18u;  // 005F8DA5 add esp, 0x18
    FstpF(c, c.esp);  // 005F8DA8 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005F8DB0);  // 005F8DAB call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005F8DB0 add esp, 0x04
    Push(c, 0x80D5D8u);  // 005F8DB3 push 0x80D5D8
    c.ecx = c.esp + 0x14u;  // 005F8DB8 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005F8DC1);  // 005F8DBC call 0x0011EB50
    Push(c, c.ebp);  // 005F8DC1 push ebp
    Push(c, c.ebp);  // 005F8DC2 push ebp
    Push(c, c.ebp);  // 005F8DC3 push ebp
    c.eax = c.esp + 0x1Cu;  // 005F8DC4 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005F8DC8 push 0xD786B4C
    Push(c, c.eax);  // 005F8DCD push eax
    W32(c.esp + 0x60u, 0x3u);  // 005F8DCE mov dword ptr [esp+0x60], 0x03
    CallAt(c, R32(0x9221C4u), 0x005F8DDC);  // 005F8DD6 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005F8DDC add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005F8DDF lea ecx, [esp+0x10]
    c.esi = c.eax;  // 005F8DE3 mov esi, eax
    W32(c.esp + 0x4Cu, c.edi);  // 005F8DE5 mov [esp+0x4C], edi
    CallAt(c, 0x0011D640, 0x005F8DEE);  // 005F8DE9 call 0x0011D640
    c.xmm[0] = X86Xmm{};  // 005F8DEE xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x808914u));  // 005F8DF1 movss xmm1, dword ptr [0x00808914]
    Push(c, 0x3F000000u);  // 005F8DF9 push 0x3F000000
    Push(c, 0x3F000000u);  // 005F8DFE push 0x3F000000
    Push(c, 0x40000000u);  // 005F8E03 push 0x40000000
    c.ecx = c.esp + 0x38u;  // 005F8E08 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 005F8E0C push ecx
    Push(c, c.esi);  // 005F8E0D push esi
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005F8E0E movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 005F8E14 movss [esp+0x44], xmm1
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005F8E1A movss [esp+0x48], xmm0
    CallAt(c, R32(0x9227A8u), 0x005F8E26);  // 005F8E20 call [0x009227A8]
    Push(c, c.esi);  // 005F8E26 push esi
    CallAt(c, R32(0x922574u), 0x005F8E2D);  // 005F8E27 call [0x00922574]
    Push(c, 0x40BCCCCDu);  // 005F8E2D push 0x40BCCCCD
    CallAt(c, R32(0x922230u), 0x005F8E38);  // 005F8E32 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EBC4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005F8E38 fadd [0x0083EBC4]
    c.esp = c.esp + 0x18u;  // 005F8E3E add esp, 0x18
    FstpF(c, c.esp);  // 005F8E41 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005F8E49);  // 005F8E44 call 0x0011E4F0
    c.eax = R32(0x921EBCu);  // 005F8E49 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005F8E4E add esp, 0x04
    if (c.eax != c.ebp) {  // 005F8E53 jz 0x005F8E5A
        c.ecx = c.eax + 0x4u;  // 005F8E55 lea ecx, [eax+0x04]
        goto loc_005F8E5C;  // 005F8E58 jmp 0x005F8E5C
    }
    c.ecx = 0u;  // 005F8E5A xor ecx, ecx
loc_005F8E5C:
    Push(c, c.ecx);  // 005F8E5C push ecx
    c.eax = c.esp;  // 005F8E5D mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005F8E5F mov [esp+0x20], esp
    W32(c.eax, 0x5u);  // 005F8E63 mov dword ptr [eax], 0x05
    c.edx = R32(c.ecx);  // 005F8E69 mov edx, [ecx]
    Push(c, c.ecx);  // 005F8E6B push ecx
    c.eax = c.esp;  // 005F8E6C mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 005F8E6E mov [esp+0x24], esp
    W32(c.eax, c.edx);  // 005F8E72 mov [eax], edx
    CallAt(c, 0x005B7DC0, 0x005F8E79);  // 005F8E74 call 0x005B7DC0
    c.eax = R32(0x921EBCu);  // 005F8E79 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005F8E7E add esp, 0x08
    if (c.eax != c.ebp) {  // 005F8E83 jz 0x005F8E8A
        c.eax = c.eax + 0x4u;  // 005F8E85 add eax, 0x04
        goto loc_005F8E8C;  // 005F8E88 jmp 0x005F8E8C
    }
    c.eax = 0u;  // 005F8E8A xor eax, eax
loc_005F8E8C:
    c.eax = R32(c.eax);  // 005F8E8C mov eax, [eax]
    Push(c, 0xD5091239u);  // 005F8E8E push 0xD5091239
    Push(c, c.eax);  // 005F8E93 push eax
    CallAt(c, R32(0x9221A4u), 0x005F8E9A);  // 005F8E94 call [0x009221A4]
    c.esi = R32(0x921EBCu);  // 005F8E9A mov esi, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005F8EA0 add esp, 0x08
    if (c.esi != c.ebp) {  // 005F8EA5 jz 0x005F8EAC
        c.esi = c.esi + 0x4u;  // 005F8EA7 add esi, 0x04
        goto loc_005F8EAE;  // 005F8EAA jmp 0x005F8EAE
    }
    c.esi = 0u;  // 005F8EAC xor esi, esi
loc_005F8EAE:
    Push(c, 0x80D2A8u);  // 005F8EAE push 0x80D2A8
    c.ecx = c.esp + 0x18u;  // 005F8EB3 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005F8EBC);  // 005F8EB7 call 0x0011EB50
    Push(c, c.eax);  // 005F8EBC push eax
    Push(c, c.ecx);  // 005F8EBD push ecx
    c.ecx = R32(c.esi);  // 005F8EBE mov ecx, [esi]
    c.eax = c.esp;  // 005F8EC0 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 005F8EC2 mov [esp+0x24], esp
    Push(c, 0x13C0D0u);  // 005F8EC6 push 0x13C0D0
    Push(c, c.ebp);  // 005F8ECB push ebp
    Push(c, c.ebp);  // 005F8ECC push ebp
    Push(c, c.ebp);  // 005F8ECD push ebp
    Push(c, c.ebp);  // 005F8ECE push ebp
    W32(c.esp + 0x68u, 0x4u);  // 005F8ECF mov dword ptr [esp+0x68], 0x04
    W32(c.eax, c.ecx);  // 005F8ED7 mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x005F8EDE);  // 005F8ED9 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 005F8EDE add esp, 0x1C
    c.ecx = c.esp + 0x14u;  // 005F8EE1 lea ecx, [esp+0x14]
    W32(c.esp + 0x4Cu, c.edi);  // 005F8EE5 mov [esp+0x4C], edi
    CallAt(c, 0x0011D640, 0x005F8EEE);  // 005F8EE9 call 0x0011D640
    W32(c.esp + 0x20u, c.ebp);  // 005F8EEE mov [esp+0x20], ebp
    W32(c.esp + 0x24u, c.ebp);  // 005F8EF2 mov [esp+0x24], ebp
    W32(c.esp + 0x28u, c.ebp);  // 005F8EF6 mov [esp+0x28], ebp
    Push(c, 0x80D2A8u);  // 005F8EFA push 0x80D2A8
    c.ecx = c.esp + 0x14u;  // 005F8EFF lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, 0x5u);  // 005F8F03 mov dword ptr [esp+0x50], 0x05
    CallAt(c, 0x0011EB50, 0x005F8F10);  // 005F8F0B call 0x0011EB50
    Push(c, c.ebp);  // 005F8F10 push ebp
    c.edx = c.esp + 0x24u;  // 005F8F11 lea edx, [esp+0x24]
    Push(c, c.edx);  // 005F8F15 push edx
    c.eax = 0x2D36ED4Eu;  // 005F8F16 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005F8F1B push eax
    c.eax = c.esp + 0x1Cu;  // 005F8F1C lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005F8F20 push eax
    W8(c.esp + 0x5Cu, uint8_t(0x6u));  // 005F8F21 mov byte ptr [esp+0x5C], 0x06
    CallAt(c, 0x0011F5D0, 0x005F8F2B);  // 005F8F26 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005F8F2B add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005F8F2E lea ecx, [esp+0x10]
    W8(c.esp + 0x4Cu, uint8_t(0x5u));  // 005F8F32 mov byte ptr [esp+0x4C], 0x05
    CallAt(c, 0x0011D640, 0x005F8F3C);  // 005F8F37 call 0x0011D640
    Push(c, 0x3F800000u);  // 005F8F3C push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x005F8F46);  // 005F8F41 call 0x0011E4F0
    c.eax = R32(c.esp + 0x2Cu);  // 005F8F46 mov eax, [esp+0x2C]
    c.ecx = 0u;  // 005F8F4A xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 005F8F4C add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 005F8F51 setnle cl
    if (c.ecx == c.ebp) goto loc_005F906F;  // 005F8F56 jz 0x005F906F
    c.edi = 0u;  // 005F8F5C xor edi, edi
    c.esi = c.ebx;  // 005F8F5E mov esi, ebx
loc_005F8F60:
    c.ebx = c.esi - 0x1u;  // 005F8F60 lea ebx, [esi-0x01]
    if (c.ebx < c.eax) {  // 005F8F65 jnb 0x005F8F70
        c.ecx = R32(c.esp + 0x20u);  // 005F8F67 mov ecx, [esp+0x20]
        c.eax = c.edi + c.ecx * 1;  // 005F8F6B lea eax, [edi+ecx*1]
        goto loc_005F8F84;  // 005F8F6E jmp 0x005F8F84
    }
    c.edx = c.esi + 0x3u;  // 005F8F70 lea edx, [esi+0x03]
    Push(c, c.edx);  // 005F8F73 push edx
    Push(c, c.esi);  // 005F8F74 push esi
    c.ecx = c.esp + 0x28u;  // 005F8F75 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x005F8F7E);  // 005F8F79 call 0x00015A90
    c.eax = R32(c.esp + 0x20u);  // 005F8F7E mov eax, [esp+0x20]
    c.eax = c.eax + c.edi;  // 005F8F82 add eax, edi
loc_005F8F84:
    c.eax = R32(c.eax);  // 005F8F84 mov eax, [eax]
    Push(c, c.eax);  // 005F8F86 push eax
    CallAt(c, R32(0x922220u), 0x005F8F8D);  // 005F8F87 call [0x00922220]
    c.esp = c.esp + 0x4u;  // 005F8F8D add esp, 0x04
    if (c.eax == 0) goto loc_005F9052;  // 005F8F92 jz 0x005F9052
    if (c.ebx < R32(c.esp + 0x28u)) {  // 005F8F9C jnb 0x005F8FA7
        c.ecx = R32(c.esp + 0x20u);  // 005F8F9E mov ecx, [esp+0x20]
        c.eax = c.edi + c.ecx * 1;  // 005F8FA2 lea eax, [edi+ecx*1]
        goto loc_005F8FBB;  // 005F8FA5 jmp 0x005F8FBB
    }
    c.edx = c.esi + 0x3u;  // 005F8FA7 lea edx, [esi+0x03]
    Push(c, c.edx);  // 005F8FAA push edx
    Push(c, c.esi);  // 005F8FAB push esi
    c.ecx = c.esp + 0x28u;  // 005F8FAC lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x005F8FB5);  // 005F8FB0 call 0x00015A90
    c.eax = R32(c.esp + 0x20u);  // 005F8FB5 mov eax, [esp+0x20]
    c.eax = c.eax + c.edi;  // 005F8FB9 add eax, edi
loc_005F8FBB:
    c.eax = R32(c.eax);  // 005F8FBB mov eax, [eax]
    Push(c, c.eax);  // 005F8FBD push eax
    CallAt(c, R32(0x922210u), 0x005F8FC4);  // 005F8FBE call [0x00922210]
    c.esp = c.esp + 0x4u;  // 005F8FC4 add esp, 0x04
    if (c.eax == 0) goto loc_005F9052;  // 005F8FC9 jz 0x005F9052
    if (c.ebx < R32(c.esp + 0x28u)) {  // 005F8FD3 jnb 0x005F8FDE
        c.ecx = R32(c.esp + 0x20u);  // 005F8FD5 mov ecx, [esp+0x20]
        c.eax = c.edi + c.ecx * 1;  // 005F8FD9 lea eax, [edi+ecx*1]
        goto loc_005F8FF2;  // 005F8FDC jmp 0x005F8FF2
    }
    c.edx = c.esi + 0x3u;  // 005F8FDE lea edx, [esi+0x03]
    Push(c, c.edx);  // 005F8FE1 push edx
    Push(c, c.esi);  // 005F8FE2 push esi
    c.ecx = c.esp + 0x28u;  // 005F8FE3 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x005F8FEC);  // 005F8FE7 call 0x00015A90
    c.eax = R32(c.esp + 0x20u);  // 005F8FEC mov eax, [esp+0x20]
    c.eax = c.eax + c.edi;  // 005F8FF0 add eax, edi
loc_005F8FF2:
    c.ecx = R32(c.eax);  // 005F8FF2 mov ecx, [eax]
    Push(c, c.ecx);  // 005F8FF4 push ecx
    c.edx = c.esp + 0x3Cu;  // 005F8FF5 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 005F8FF9 push edx
    CallAt(c, R32(0x922B20u), 0x005F9000);  // 005F8FFA call [0x00922B20]
    c.ecx = R32(c.eax);  // 005F9000 mov ecx, [eax]
    W32(c.esp + 0x34u, c.ecx);  // 005F9002 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x4u);  // 005F9006 mov edx, [eax+0x04]
    W32(c.esp + 0x38u, c.edx);  // 005F9009 mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 005F900D mov eax, [eax+0x08]
    W32(c.esp + 0x3Cu, c.eax);  // 005F9010 mov [esp+0x3C], eax
    c.eax = R32(c.esp + 0x30u);  // 005F9014 mov eax, [esp+0x30]
    c.esp = c.esp + 0x8u;  // 005F9018 add esp, 0x08
    if (c.ebx < c.eax) {  // 005F901D jnb 0x005F9028
        c.ecx = R32(c.esp + 0x20u);  // 005F901F mov ecx, [esp+0x20]
        c.eax = c.edi + c.ecx * 1;  // 005F9023 lea eax, [edi+ecx*1]
        goto loc_005F903C;  // 005F9026 jmp 0x005F903C
    }
    c.edx = c.esi + 0x3u;  // 005F9028 lea edx, [esi+0x03]
    Push(c, c.edx);  // 005F902B push edx
    Push(c, c.esi);  // 005F902C push esi
    c.ecx = c.esp + 0x28u;  // 005F902D lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x005F9036);  // 005F9031 call 0x00015A90
    c.eax = R32(c.esp + 0x20u);  // 005F9036 mov eax, [esp+0x20]
    c.eax = c.eax + c.edi;  // 005F903A add eax, edi
loc_005F903C:
    c.eax = R32(c.eax);  // 005F903C mov eax, [eax]
    c.ecx = c.esp + 0x2Cu;  // 005F903E lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 005F9042 push ecx
    Push(c, 0x461C4000u);  // 005F9043 push 0x461C4000
    Push(c, c.eax);  // 005F9048 push eax
    CallAt(c, R32(0x922558u), 0x005F904F);  // 005F9049 call [0x00922558]
    c.esp = c.esp + 0xCu;  // 005F904F add esp, 0x0C
loc_005F9052:
    c.eax = R32(c.esp + 0x28u);  // 005F9052 mov eax, [esp+0x28]
    c.esi = c.esi + 1u;  // 005F9056 inc esi
    c.ecx = 0u;  // 005F9057 xor ecx, ecx
    c.edi = c.edi + 0x4u;  // 005F9059 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 005F905C lea edx, [esi-0x01]
    SetLow8(c.ecx, (int32_t(c.edx) < int32_t(c.eax)) ? 1u : 0u);  // 005F9061 setl cl
    if (c.ecx != c.ebp) goto loc_005F8F60;  // 005F9066 jnz 0x005F8F60
    c.edi = c.edi | 0xFFFFFFFFu;  // 005F906C or edi, 0xFFFFFFFF
loc_005F906F:
    Push(c, 0x40000000u);  // 005F906F push 0x40000000
    CallAt(c, 0x0011E4F0, 0x005F9079);  // 005F9074 call 0x0011E4F0
    c.eax = R32(0x921EBCu);  // 005F9079 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005F907E add esp, 0x04
    if (c.eax != c.ebp) {  // 005F9083 jz 0x005F908A
        c.eax = c.eax + 0x4u;  // 005F9085 add eax, 0x04
        goto loc_005F908C;  // 005F9088 jmp 0x005F908C
    }
    c.eax = 0u;  // 005F908A xor eax, eax
loc_005F908C:
    c.eax = R32(c.eax);  // 005F908C mov eax, [eax]
    Push(c, 0xD509123Eu);  // 005F908E push 0xD509123E
    Push(c, c.eax);  // 005F9093 push eax
    CallAt(c, R32(0x9221A4u), 0x005F909A);  // 005F9094 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 005F909A add esp, 0x08
    Push(c, 0x82DDA8u);  // 005F909D push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 005F90A2 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005F90AB);  // 005F90A6 call 0x0011EB50
    SetLow8(c.ebx, 0x7u);  // 005F90AB mov bl, 0x07
    Push(c, 0x80D2A0u);  // 005F90AD push 0x80D2A0
    c.ecx = c.esp + 0x14u;  // 005F90B2 lea ecx, [esp+0x14]
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 005F90B6 mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011EB50, 0x005F90BF);  // 005F90BA call 0x0011EB50
    Push(c, c.ebp);  // 005F90BF push ebp
    Push(c, c.ebp);  // 005F90C0 push ebp
    c.eax = c.esp + 0x1Cu;  // 005F90C1 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005F90C5 push eax
    c.ecx = c.esp + 0x1Cu;  // 005F90C6 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005F90CA push ecx
    W8(c.esp + 0x5Cu, uint8_t(0x8u));  // 005F90CB mov byte ptr [esp+0x5C], 0x08
    CallAt(c, R32(0x9221CCu), 0x005F90D6);  // 005F90D0 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 005F90D6 add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x18u, c.eax);  // 005F90DB mov [esp+0x18], eax
    if (ua == ub) {  // 005F90DF jnz 0x005F90E5
        W32(c.esp + 0x18u, c.ebp);  // 005F90E1 mov [esp+0x18], ebp
    }
    c.ecx = c.esp + 0x10u;  // 005F90E5 lea ecx, [esp+0x10]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 005F90E9 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x005F90F2);  // 005F90ED call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 005F90F2 lea ecx, [esp+0x14]
    W8(c.esp + 0x4Cu, uint8_t(0x5u));  // 005F90F6 mov byte ptr [esp+0x4C], 0x05
    CallAt(c, 0x0011D640, 0x005F9100);  // 005F90FB call 0x0011D640
    c.edx = R32(0x921EBCu);  // 005F9100 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x7F8u);  // 005F9106 mov eax, [edx+0x7F8]
    c.ecx = c.esp + 0x18u;  // 005F910C lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005F9110 push ecx
    Push(c, c.eax);  // 005F9111 push eax
    CallAt(c, R32(0x922618u), 0x005F9118);  // 005F9112 call [0x00922618]
    c.xmm[0] = X86Xmm{};  // 005F9118 xorps xmm0, xmm0
    c.edx = R32(0x921EBCu);  // 005F911B mov edx, [0x00921EBC]
    Push(c, c.ebp);  // 005F9121 push ebp
    Push(c, c.ebp);  // 005F9122 push ebp
    Push(c, 0x3F800000u);  // 005F9123 push 0x3F800000
    c.ecx = c.esp + 0x4Cu;  // 005F9128 lea ecx, [esp+0x4C]
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 005F912C movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 005F9132 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 005F9138 movss [esp+0x54], xmm0
    c.eax = R32(c.edx + 0x8C8u);  // 005F913E mov eax, [edx+0x8C8]
    Push(c, c.ecx);  // 005F9144 push ecx
    Push(c, c.eax);  // 005F9145 push eax
    CallAt(c, R32(0x922794u), 0x005F914C);  // 005F9146 call [0x00922794]
    c.edx = R32(0x921EBCu);  // 005F914C mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x8C8u);  // 005F9152 mov eax, [edx+0x8C8]
    Push(c, c.eax);  // 005F9158 push eax
    CallAt(c, R32(0x922574u), 0x005F915F);  // 005F9159 call [0x00922574]
    c.eax = R32(c.esp + 0x40u);  // 005F915F mov eax, [esp+0x40]
    c.esp = c.esp + 0x20u;  // 005F9163 add esp, 0x20
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x4Cu, c.edi);  // 005F9168 mov [esp+0x4C], edi
    if (ua != ub) {  // 005F916C jz 0x005F9177
        Push(c, c.eax);  // 005F916E push eax
        CallAt(c, 0x002F5E10, 0x005F9174);  // 005F916F call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005F9174 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x44u);  // 005F9177 mov ecx, [esp+0x44]
    c.edi = Pop(c);  // 005F917B pop edi
    c.esi = Pop(c);  // 005F917C pop esi
    c.ebp = Pop(c);  // 005F917D pop ebp
    W32(c.fs_base, c.ecx);  // 005F917E mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005F9185 pop ebx
    c.esp = c.esp + 0x40u;  // 005F9186 add esp, 0x40
    return Ret(c);  // 005F9189 ret
}

// BroLvl_gela_SkipToEvent10_WaitTillLoop_5FBA30 (005FBA30): the texts skipto, gela_bunkers, gela_dyn_vehicles1, gela_zone15, gela_dyn_vehicles2, gela_zone18, trig_evnt10_start, clear_squad_array, 1000; calls ScriptString_FromText, BroLvl_gela_FindZone_GameApi_SetFloat34AndBump, BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800, BroLvl_gela_WaitOnZone_WaitOnObject_5BD7B0, ScriptString_Release, Scr_WaitTill, Scr_GetArgStrings, DynArray_Resize, BroLvl_gela_SetFriendlyChain; the script interface's 0x9222DC, 0x9221C4, 0x922214, 0x922210, 0x922DF4, 0x922A44, 0x92268C, 0x922928, 0x92216C; a loop; an SEH frame
void BroLvl_gela_SkipToEvent10_WaitTillLoop_5FBA30(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005FBA30 push 0xFFFFFFFF
    Push(c, 0x352AC5u);  // 005FBA32 push 0x352AC5
    c.eax = R32(c.fs_base);  // 005FBA37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005FBA3D push eax
    W32(c.fs_base, c.esp);  // 005FBA3E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005FBA45 push ecx
    Push(c, c.ebx);  // 005FBA46 push ebx
    Push(c, c.ebp);  // 005FBA47 push ebp
    Push(c, c.esi);  // 005FBA48 push esi
    Push(c, c.edi);  // 005FBA49 push edi
    Push(c, 0x7F4CCCu);  // 005FBA4A push 0x7F4CCC
    CallAt(c, R32(0x9222DCu), 0x005FBA55);  // 005FBA4F call [0x009222DC]
    c.esp = c.esp + 0x4u;  // 005FBA55 add esp, 0x04
    if (int32_t(c.eax) <= int32_t(0x9u)) goto loc_005FBAC4;  // 005FBA5B jle 0x005FBAC4
    c.eax = R32(0x921EBCu);  // 005FBA5D mov eax, [0x00921EBC]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x8C0u)));  // 005FBA62 mov cl, byte ptr [eax+0x8C0]
    if ((c.ecx & 0xFF) != 0) goto loc_005FBAC4;  // 005FBA6A jnz 0x005FBAC4
    Push(c, c.ecx);  // 005FBA6C push ecx
    c.ecx = c.esp;  // 005FBA6D mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005FBA6F mov [esp+0x14], esp
    Push(c, 0x80A3B0u);  // 005FBA73 push 0x80A3B0
    CallAt(c, 0x0011EB50, 0x005FBA7D);  // 005FBA78 call 0x0011EB50
    CallAt(c, 0x005BD860, 0x005FBA82);  // 005FBA7D call 0x005BD860
    c.ecx = c.esp;  // 005FBA82 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005FBA84 mov [esp+0x14], esp
    Push(c, 0x808F48u);  // 005FBA88 push 0x808F48
    CallAt(c, 0x0011EB50, 0x005FBA92);  // 005FBA8D call 0x0011EB50
    CallAt(c, 0x005BD860, 0x005FBA97);  // 005FBA92 call 0x005BD860
    c.ecx = c.esp;  // 005FBA97 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005FBA99 mov [esp+0x14], esp
    Push(c, 0x809218u);  // 005FBA9D push 0x809218
    CallAt(c, 0x0011EB50, 0x005FBAA7);  // 005FBAA2 call 0x0011EB50
    CallAt(c, 0x005BD800, 0x005FBAAC);  // 005FBAA7 call 0x005BD800
    c.ecx = c.esp;  // 005FBAAC mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005FBAAE mov [esp+0x14], esp
    Push(c, 0x808F34u);  // 005FBAB2 push 0x808F34
    CallAt(c, 0x0011EB50, 0x005FBABC);  // 005FBAB7 call 0x0011EB50
    CallAt(c, 0x005BD800, 0x005FBAC1);  // 005FBABC call 0x005BD800
    c.esp = c.esp + 0x4u;  // 005FBAC1 add esp, 0x04
loc_005FBAC4:
    Push(c, c.ecx);  // 005FBAC4 push ecx
    c.ecx = c.esp;  // 005FBAC5 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005FBAC7 mov [esp+0x14], esp
    Push(c, 0x8091D0u);  // 005FBACB push 0x8091D0
    CallAt(c, 0x0011EB50, 0x005FBAD5);  // 005FBAD0 call 0x0011EB50
    CallAt(c, 0x005BD7B0, 0x005FBADA);  // 005FBAD5 call 0x005BD7B0
    c.esp = c.esp + 0x4u;  // 005FBADA add esp, 0x04
    Push(c, 0x80D82Cu);  // 005FBADD push 0x80D82C
    c.ecx = c.esp + 0x14u;  // 005FBAE2 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005FBAEB);  // 005FBAE6 call 0x0011EB50
    c.edi = 0u;  // 005FBAEB xor edi, edi
    Push(c, c.edi);  // 005FBAED push edi
    Push(c, c.edi);  // 005FBAEE push edi
    Push(c, c.edi);  // 005FBAEF push edi
    c.ecx = c.esp + 0x1Cu;  // 005FBAF0 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005FBAF4 push 0xD786B4C
    Push(c, c.ecx);  // 005FBAF9 push ecx
    W32(c.esp + 0x30u, c.edi);  // 005FBAFA mov [esp+0x30], edi
    CallAt(c, R32(0x9221C4u), 0x005FBB04);  // 005FBAFE call [0x009221C4]
    Push(c, c.eax);  // 005FBB04 push eax
    CallAt(c, R32(0x922214u), 0x005FBB0B);  // 005FBB05 call [0x00922214]
    c.esp = c.esp + 0x18u;  // 005FBB0B add esp, 0x18
    SetLow8(c.ebx, (c.eax != 0) ? 1u : 0u);  // 005FBB10 setnz bl
    c.esi = c.esi | 0xFFFFFFFFu;  // 005FBB13 or esi, 0xFFFFFFFF
    c.ecx = c.esp + 0x10u;  // 005FBB16 lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, c.esi);  // 005FBB1A mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x005FBB23);  // 005FBB1E call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_005FBB50;  // 005FBB25 jz 0x005FBB50
    c.eax = R32(0x921EBCu);  // 005FBB27 mov eax, [0x00921EBC]
    if (c.eax != c.edi) {  // 005FBB2E jz 0x005FBB35
        c.eax = c.eax + 0x4u;  // 005FBB30 add eax, 0x04
        goto loc_005FBB37;  // 005FBB33 jmp 0x005FBB37
    }
    c.eax = 0u;  // 005FBB35 xor eax, eax
loc_005FBB37:
    c.edx = R32(c.eax);  // 005FBB37 mov edx, [eax]
    c.ecx = 0x80B7E315u;  // 005FBB39 mov ecx, 0x80B7E315
    Push(c, c.ecx);  // 005FBB3E push ecx
    Push(c, c.ecx);  // 005FBB3F push ecx
    c.ecx = c.esp;  // 005FBB40 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005FBB42 mov [esp+0x18], esp
    W32(c.ecx, c.edx);  // 005FBB46 mov [ecx], edx
    CallAt(c, 0x0011E570, 0x005FBB4D);  // 005FBB48 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005FBB4D add esp, 0x08
loc_005FBB50:
    Push(c, 0x80A2ECu);  // 005FBB50 push 0x80A2EC
    c.ecx = c.esp + 0x14u;  // 005FBB55 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005FBB5E);  // 005FBB59 call 0x0011EB50
    c.ecx = R32(0x921EBCu);  // 005FBB5E mov ecx, [0x00921EBC]
    Push(c, c.edi);  // 005FBB64 push edi
    c.ecx = c.ecx + 0x8ACu;  // 005FBB65 add ecx, 0x8AC
    Push(c, c.ecx);  // 005FBB6B push ecx
    c.eax = 0x2D36ED4Eu;  // 005FBB6C mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005FBB71 push eax
    c.edx = c.esp + 0x1Cu;  // 005FBB72 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005FBB76 push edx
    W32(c.esp + 0x2Cu, 0x1u);  // 005FBB77 mov dword ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011F5D0, 0x005FBB84);  // 005FBB7F call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005FBB84 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005FBB87 lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, c.esi);  // 005FBB8B mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x005FBB94);  // 005FBB8F call 0x0011D640
    c.esi = R32(0x921EBCu);  // 005FBB94 mov esi, [0x00921EBC]
    c.eax = R32(c.esi + 0x8B4u);  // 005FBB9A mov eax, [esi+0x8B4]
    c.esi = c.esi + 0x8ACu;  // 005FBBA0 add esi, 0x8AC
    if (c.eax <= c.edi) {  // 005FBBA8 jnbe 0x005FBBB5
        Push(c, 0x4u);  // 005FBBAA push 0x04
        Push(c, 0x1u);  // 005FBBAC push 0x01
        c.ecx = c.esi;  // 005FBBAE mov ecx, esi
        CallAt(c, 0x00015A90, 0x005FBBB5);  // 005FBBB0 call 0x00015A90
    }
    c.eax = R32(0x921EBCu);  // 005FBBB5 mov eax, [0x00921EBC]
    c.esi = R32(c.esi);  // 005FBBBA mov esi, [esi]
    c.ecx = R32(c.eax + 0x864u);  // 005FBBBC mov ecx, [eax+0x864]
    W32(c.esi, c.ecx);  // 005FBBC2 mov [esi], ecx
    c.esi = R32(0x921EBCu);  // 005FBBC4 mov esi, [0x00921EBC]
    c.eax = R32(c.esi + 0x8B4u);  // 005FBBCA mov eax, [esi+0x8B4]
    c.esi = c.esi + 0x8ACu;  // 005FBBD0 add esi, 0x8AC
    if (c.eax <= 0x2u) {  // 005FBBD9 jnbe 0x005FBBE6
        Push(c, 0x6u);  // 005FBBDB push 0x06
        Push(c, 0x3u);  // 005FBBDD push 0x03
        c.ecx = c.esi;  // 005FBBDF mov ecx, esi
        CallAt(c, 0x00015A90, 0x005FBBE6);  // 005FBBE1 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005FBBE6 mov eax, [esi]
    c.edx = R32(0x921EBCu);  // 005FBBE8 mov edx, [0x00921EBC]
    c.ecx = R32(c.edx + 0x848u);  // 005FBBEE mov ecx, [edx+0x848]
    c.eax = c.eax + 0x8u;  // 005FBBF4 add eax, 0x08
    W32(c.eax, c.ecx);  // 005FBBF7 mov [eax], ecx
    c.esi = R32(0x921EBCu);  // 005FBBF9 mov esi, [0x00921EBC]
    c.eax = R32(c.esi + 0x8B4u);  // 005FBBFF mov eax, [esi+0x8B4]
    c.esi = c.esi + 0x8ACu;  // 005FBC05 add esi, 0x8AC
    if (c.eax <= 0x3u) {  // 005FBC0E jnbe 0x005FBC1B
        Push(c, 0x7u);  // 005FBC10 push 0x07
        Push(c, 0x4u);  // 005FBC12 push 0x04
        c.ecx = c.esi;  // 005FBC14 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005FBC1B);  // 005FBC16 call 0x00015A90
    }
    c.edx = R32(0x921EBCu);  // 005FBC1B mov edx, [0x00921EBC]
    c.eax = R32(c.esi);  // 005FBC21 mov eax, [esi]
    c.ecx = R32(c.edx + 0x840u);  // 005FBC23 mov ecx, [edx+0x840]
    Push(c, c.ecx);  // 005FBC29 push ecx
    c.eax = c.eax + 0xCu;  // 005FBC2A add eax, 0x0C
    W32(c.eax, c.ecx);  // 005FBC2D mov [eax], ecx
    c.ecx = c.esp;  // 005FBC2F mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005FBC31 mov [esp+0x14], esp
    Push(c, 0x83B5F4u);  // 005FBC35 push 0x83B5F4
    CallAt(c, 0x0011EB50, 0x005FBC3F);  // 005FBC3A call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005FBC44);  // 005FBC3F call 0x005BD570
    c.eax = R32(0x921EBCu);  // 005FBC44 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x8B4u);  // 005FBC49 mov ecx, [eax+0x8B4]
    c.esp = c.esp + 0x4u;  // 005FBC4F add esp, 0x04
    if (int32_t(c.ecx) <= int32_t(c.edi)) goto loc_005FBD58;  // 005FBC54 jle 0x005FBD58
    c.esi = 0x1u;  // 005FBC5A mov esi, 0x01
loc_005FBC60:
    c.ebx = c.eax + 0x8ACu;  // 005FBC60 lea ebx, [eax+0x8AC]
    c.eax = R32(c.ebx + 0x8u);  // 005FBC66 mov eax, [ebx+0x08]
    c.ebp = c.esi - 0x1u;  // 005FBC69 lea ebp, [esi-0x01]
    if (c.ebp >= c.eax) {  // 005FBC6E jb 0x005FBC7C
        c.edx = c.esi + 0x3u;  // 005FBC70 lea edx, [esi+0x03]
        Push(c, c.edx);  // 005FBC73 push edx
        Push(c, c.esi);  // 005FBC74 push esi
        c.ecx = c.ebx;  // 005FBC75 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x005FBC7C);  // 005FBC77 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 005FBC7C mov eax, [ebx]
    c.eax = c.eax + c.edi;  // 005FBC7E add eax, edi
    c.eax = R32(c.eax);  // 005FBC80 mov eax, [eax]
    Push(c, c.eax);  // 005FBC82 push eax
    CallAt(c, R32(0x922210u), 0x005FBC89);  // 005FBC83 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 005FBC89 add esp, 0x04
    if (c.eax != 0) {  // 005FBC8E jz 0x005FBD3E
        c.ebx = R32(0x921EBCu);  // 005FBC94 mov ebx, [0x00921EBC]
        c.eax = R32(c.ebx + 0x8B4u);  // 005FBC9A mov eax, [ebx+0x8B4]
        c.ebx = c.ebx + 0x8ACu;  // 005FBCA0 add ebx, 0x8AC
        if (c.ebp >= c.eax) {  // 005FBCA8 jb 0x005FBCB6
            c.eax = c.esi + 0x3u;  // 005FBCAA lea eax, [esi+0x03]
            Push(c, c.eax);  // 005FBCAD push eax
            Push(c, c.esi);  // 005FBCAE push esi
            c.ecx = c.ebx;  // 005FBCAF mov ecx, ebx
            CallAt(c, 0x00015A90, 0x005FBCB6);  // 005FBCB1 call 0x00015A90
        }
        c.eax = R32(c.ebx);  // 005FBCB6 mov eax, [ebx]
        c.ecx = R32(c.eax + c.edi * 1);  // 005FBCB8 mov ecx, [eax+edi*1]
        c.eax = c.eax + c.edi;  // 005FBCBB add eax, edi
        Push(c, 0x41800000u);  // 005FBCBD push 0x41800000
        Push(c, c.ecx);  // 005FBCC2 push ecx
        CallAt(c, R32(0x922DF4u), 0x005FBCC9);  // 005FBCC3 call [0x00922DF4]
        c.ebx = R32(0x921EBCu);  // 005FBCC9 mov ebx, [0x00921EBC]
        c.eax = R32(c.ebx + 0x8B4u);  // 005FBCCF mov eax, [ebx+0x8B4]
        c.ebx = c.ebx + 0x8ACu;  // 005FBCD5 add ebx, 0x8AC
        c.esp = c.esp + 0x8u;  // 005FBCDB add esp, 0x08
        if (c.ebp >= c.eax) {  // 005FBCE0 jb 0x005FBCEE
            c.edx = c.esi + 0x3u;  // 005FBCE2 lea edx, [esi+0x03]
            Push(c, c.edx);  // 005FBCE5 push edx
            Push(c, c.esi);  // 005FBCE6 push esi
            c.ecx = c.ebx;  // 005FBCE7 mov ecx, ebx
            CallAt(c, 0x00015A90, 0x005FBCEE);  // 005FBCE9 call 0x00015A90
        }
        c.eax = R32(c.ebx);  // 005FBCEE mov eax, [ebx]
        c.eax = c.eax + c.edi;  // 005FBCF0 add eax, edi
        c.eax = R32(c.eax);  // 005FBCF2 mov eax, [eax]
        Push(c, c.eax);  // 005FBCF4 push eax
        CallAt(c, R32(0x922A44u), 0x005FBCFB);  // 005FBCF5 call [0x00922A44]
        c.ebx = R32(0x921EBCu);  // 005FBCFB mov ebx, [0x00921EBC]
        c.eax = R32(c.ebx + 0x8B4u);  // 005FBD01 mov eax, [ebx+0x8B4]
        c.ebx = c.ebx + 0x8ACu;  // 005FBD07 add ebx, 0x8AC
        c.esp = c.esp + 0x4u;  // 005FBD0D add esp, 0x04
        if (c.ebp >= c.eax) {  // 005FBD12 jb 0x005FBD20
            c.ecx = c.esi + 0x3u;  // 005FBD14 lea ecx, [esi+0x03]
            Push(c, c.ecx);  // 005FBD17 push ecx
            Push(c, c.esi);  // 005FBD18 push esi
            c.ecx = c.ebx;  // 005FBD19 mov ecx, ebx
            CallAt(c, 0x00015A90, 0x005FBD20);  // 005FBD1B call 0x00015A90
        }
        c.edx = R32(0x921EBCu);  // 005FBD20 mov edx, [0x00921EBC]
        c.eax = R32(c.ebx);  // 005FBD26 mov eax, [ebx]
        c.ecx = R32(c.edx + 0x7F8u);  // 005FBD28 mov ecx, [edx+0x7F8]
        c.edx = R32(c.eax + c.edi * 1);  // 005FBD2E mov edx, [eax+edi*1]
        c.eax = c.eax + c.edi;  // 005FBD31 add eax, edi
        Push(c, c.ecx);  // 005FBD33 push ecx
        Push(c, c.edx);  // 005FBD34 push edx
        CallAt(c, R32(0x92268Cu), 0x005FBD3B);  // 005FBD35 call [0x0092268C]
        c.esp = c.esp + 0x8u;  // 005FBD3B add esp, 0x08
    }
    c.eax = R32(0x921EBCu);  // 005FBD3E mov eax, [0x00921EBC]
    c.edx = R32(c.eax + 0x8B4u);  // 005FBD43 mov edx, [eax+0x8B4]
    c.esi = c.esi + 1u;  // 005FBD49 inc esi
    c.ecx = c.esi - 0x1u;  // 005FBD4A lea ecx, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 005FBD4D add edi, 0x04
    if (int32_t(c.ecx) < int32_t(c.edx)) goto loc_005FBC60;  // 005FBD52 jl 0x005FBC60
loc_005FBD58:
    Push(c, c.ecx);  // 005FBD58 push ecx
    c.ecx = c.esp;  // 005FBD59 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005FBD5B mov [esp+0x14], esp
    Push(c, 0x83B5F4u);  // 005FBD5F push 0x83B5F4
    CallAt(c, 0x0011EB50, 0x005FBD69);  // 005FBD64 call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005FBD6E);  // 005FBD69 call 0x005BD570
    c.eax = R32(0x921EBCu);  // 005FBD6E mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005FBD73 add esp, 0x04
    if (c.eax != 0) {  // 005FBD78 jz 0x005FBD7F
        c.eax = c.eax + 0x4u;  // 005FBD7A add eax, 0x04
        goto loc_005FBD81;  // 005FBD7D jmp 0x005FBD81
    }
    c.eax = 0u;  // 005FBD7F xor eax, eax
loc_005FBD81:
    c.esi = R32(c.eax);  // 005FBD81 mov esi, [eax]
    Push(c, 0xCu);  // 005FBD83 push 0x0C
    CallAt(c, R32(0x922928u), 0x005FBD8B);  // 005FBD85 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FBD8B add esp, 0x04
    if (c.eax != 0) {  // 005FBD90 jz 0x005FBDA4
        W32(c.eax, 0x7F5BA0u);  // 005FBD92 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5D37E0u);  // 005FBD98 mov dword ptr [eax+0x04], 0x5D37E0
        W32(c.eax + 0x8u, c.esi);  // 005FBD9F mov [eax+0x08], esi
        goto loc_005FBDA6;  // 005FBDA2 jmp 0x005FBDA6
    }
    c.eax = 0u;  // 005FBDA4 xor eax, eax
loc_005FBDA6:
    Push(c, 0x0u);  // 005FBDA6 push 0x00
    Push(c, c.eax);  // 005FBDA8 push eax
    Push(c, c.esi);  // 005FBDA9 push esi
    Push(c, 0x0u);  // 005FBDAA push 0x00
    Push(c, 0x0u);  // 005FBDAC push 0x00
    Push(c, 0x0u);  // 005FBDAE push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FBDB6);  // 005FBDB0 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005FBDB6 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005FBDBB add esp, 0x18
    if (c.eax != 0) {  // 005FBDC0 jz 0x005FBDC7
        c.eax = c.eax + 0x4u;  // 005FBDC2 add eax, 0x04
        goto loc_005FBDC9;  // 005FBDC5 jmp 0x005FBDC9
    }
    c.eax = 0u;  // 005FBDC7 xor eax, eax
loc_005FBDC9:
    c.esi = R32(c.eax);  // 005FBDC9 mov esi, [eax]
    Push(c, 0xCu);  // 005FBDCB push 0x0C
    CallAt(c, R32(0x922928u), 0x005FBDD3);  // 005FBDCD call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FBDD3 add esp, 0x04
    if (c.eax != 0) {  // 005FBDD8 jz 0x005FBDEC
        W32(c.eax, 0x7F5BA0u);  // 005FBDDA mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5B8710u);  // 005FBDE0 mov dword ptr [eax+0x04], 0x5B8710
        W32(c.eax + 0x8u, c.esi);  // 005FBDE7 mov [eax+0x08], esi
        goto loc_005FBDEE;  // 005FBDEA jmp 0x005FBDEE
    }
    c.eax = 0u;  // 005FBDEC xor eax, eax
loc_005FBDEE:
    Push(c, 0x0u);  // 005FBDEE push 0x00
    Push(c, c.eax);  // 005FBDF0 push eax
    Push(c, c.esi);  // 005FBDF1 push esi
    Push(c, 0x0u);  // 005FBDF2 push 0x00
    Push(c, 0x0u);  // 005FBDF4 push 0x00
    Push(c, 0x0u);  // 005FBDF6 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FBDFE);  // 005FBDF8 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005FBDFE mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005FBE03 add esp, 0x18
    if (c.eax != 0) {  // 005FBE08 jz 0x005FBE0F
        c.eax = c.eax + 0x4u;  // 005FBE0A add eax, 0x04
        goto loc_005FBE11;  // 005FBE0D jmp 0x005FBE11
    }
    c.eax = 0u;  // 005FBE0F xor eax, eax
loc_005FBE11:
    c.esi = R32(c.eax);  // 005FBE11 mov esi, [eax]
    Push(c, 0xCu);  // 005FBE13 push 0x0C
    CallAt(c, R32(0x922928u), 0x005FBE1B);  // 005FBE15 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FBE1B add esp, 0x04
    if (c.eax != 0) {  // 005FBE20 jz 0x005FBE34
        W32(c.eax, 0x7F5BA0u);  // 005FBE22 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5E8E30u);  // 005FBE28 mov dword ptr [eax+0x04], 0x5E8E30
        W32(c.eax + 0x8u, c.esi);  // 005FBE2F mov [eax+0x08], esi
        goto loc_005FBE36;  // 005FBE32 jmp 0x005FBE36
    }
    c.eax = 0u;  // 005FBE34 xor eax, eax
loc_005FBE36:
    Push(c, 0x0u);  // 005FBE36 push 0x00
    Push(c, c.eax);  // 005FBE38 push eax
    Push(c, c.esi);  // 005FBE39 push esi
    Push(c, 0x0u);  // 005FBE3A push 0x00
    Push(c, 0x0u);  // 005FBE3C push 0x00
    Push(c, 0x0u);  // 005FBE3E push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FBE46);  // 005FBE40 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005FBE46 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005FBE4B add esp, 0x18
    if (c.eax != 0) {  // 005FBE50 jz 0x005FBE57
        c.eax = c.eax + 0x4u;  // 005FBE52 add eax, 0x04
        goto loc_005FBE59;  // 005FBE55 jmp 0x005FBE59
    }
    c.eax = 0u;  // 005FBE57 xor eax, eax
loc_005FBE59:
    c.esi = R32(c.eax);  // 005FBE59 mov esi, [eax]
    Push(c, 0xCu);  // 005FBE5B push 0x0C
    CallAt(c, R32(0x922928u), 0x005FBE63);  // 005FBE5D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FBE63 add esp, 0x04
    if (c.eax != 0) {  // 005FBE68 jz 0x005FBE7C
        W32(c.eax, 0x7F5BA0u);  // 005FBE6A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5D38D0u);  // 005FBE70 mov dword ptr [eax+0x04], 0x5D38D0
        W32(c.eax + 0x8u, c.esi);  // 005FBE77 mov [eax+0x08], esi
        goto loc_005FBE7E;  // 005FBE7A jmp 0x005FBE7E
    }
    c.eax = 0u;  // 005FBE7C xor eax, eax
loc_005FBE7E:
    Push(c, 0x0u);  // 005FBE7E push 0x00
    Push(c, c.eax);  // 005FBE80 push eax
    Push(c, c.esi);  // 005FBE81 push esi
    Push(c, 0x0u);  // 005FBE82 push 0x00
    Push(c, 0x0u);  // 005FBE84 push 0x00
    Push(c, 0x0u);  // 005FBE86 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FBE8E);  // 005FBE88 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005FBE8E mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005FBE93 add esp, 0x18
    if (c.eax != 0) {  // 005FBE98 jz 0x005FBE9F
        c.eax = c.eax + 0x4u;  // 005FBE9A add eax, 0x04
        goto loc_005FBEA1;  // 005FBE9D jmp 0x005FBEA1
    }
    c.eax = 0u;  // 005FBE9F xor eax, eax
loc_005FBEA1:
    c.esi = R32(c.eax);  // 005FBEA1 mov esi, [eax]
    Push(c, 0xCu);  // 005FBEA3 push 0x0C
    CallAt(c, R32(0x922928u), 0x005FBEAB);  // 005FBEA5 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FBEAB add esp, 0x04
    if (c.eax != 0) {  // 005FBEB0 jz 0x005FBEC4
        W32(c.eax, 0x7F5BA0u);  // 005FBEB2 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5FA080u);  // 005FBEB8 mov dword ptr [eax+0x04], 0x5FA080
        W32(c.eax + 0x8u, c.esi);  // 005FBEBF mov [eax+0x08], esi
        goto loc_005FBEC6;  // 005FBEC2 jmp 0x005FBEC6
    }
    c.eax = 0u;  // 005FBEC4 xor eax, eax
loc_005FBEC6:
    Push(c, 0x0u);  // 005FBEC6 push 0x00
    Push(c, c.eax);  // 005FBEC8 push eax
    Push(c, c.esi);  // 005FBEC9 push esi
    Push(c, 0x0u);  // 005FBECA push 0x00
    Push(c, 0x0u);  // 005FBECC push 0x00
    Push(c, 0x0u);  // 005FBECE push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FBED6);  // 005FBED0 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005FBED6 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005FBEDB add esp, 0x18
    if (c.eax != 0) {  // 005FBEE0 jz 0x005FBEE7
        c.eax = c.eax + 0x4u;  // 005FBEE2 add eax, 0x04
        goto loc_005FBEE9;  // 005FBEE5 jmp 0x005FBEE9
    }
    c.eax = 0u;  // 005FBEE7 xor eax, eax
loc_005FBEE9:
    c.esi = R32(c.eax);  // 005FBEE9 mov esi, [eax]
    Push(c, 0xCu);  // 005FBEEB push 0x0C
    CallAt(c, R32(0x922928u), 0x005FBEF3);  // 005FBEED call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FBEF3 add esp, 0x04
    if (c.eax != 0) {  // 005FBEF8 jz 0x005FBF0C
        W32(c.eax, 0x7F5BA0u);  // 005FBEFA mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5E0B20u);  // 005FBF00 mov dword ptr [eax+0x04], 0x5E0B20
        W32(c.eax + 0x8u, c.esi);  // 005FBF07 mov [eax+0x08], esi
        goto loc_005FBF0E;  // 005FBF0A jmp 0x005FBF0E
    }
    c.eax = 0u;  // 005FBF0C xor eax, eax
loc_005FBF0E:
    Push(c, 0x0u);  // 005FBF0E push 0x00
    Push(c, c.eax);  // 005FBF10 push eax
    Push(c, c.esi);  // 005FBF11 push esi
    Push(c, 0x0u);  // 005FBF12 push 0x00
    Push(c, 0x0u);  // 005FBF14 push 0x00
    Push(c, 0x0u);  // 005FBF16 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FBF1E);  // 005FBF18 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005FBF1E mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005FBF23 add esp, 0x18
    if (c.eax != 0) {  // 005FBF28 jz 0x005FBF2F
        c.eax = c.eax + 0x4u;  // 005FBF2A add eax, 0x04
        goto loc_005FBF31;  // 005FBF2D jmp 0x005FBF31
    }
    c.eax = 0u;  // 005FBF2F xor eax, eax
loc_005FBF31:
    c.esi = R32(c.eax);  // 005FBF31 mov esi, [eax]
    Push(c, 0xCu);  // 005FBF33 push 0x0C
    CallAt(c, R32(0x922928u), 0x005FBF3B);  // 005FBF35 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FBF3B add esp, 0x04
    if (c.eax != 0) {  // 005FBF40 jz 0x005FBF54
        W32(c.eax, 0x7F5BA0u);  // 005FBF42 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5B8870u);  // 005FBF48 mov dword ptr [eax+0x04], 0x5B8870
        W32(c.eax + 0x8u, c.esi);  // 005FBF4F mov [eax+0x08], esi
        goto loc_005FBF56;  // 005FBF52 jmp 0x005FBF56
    }
    c.eax = 0u;  // 005FBF54 xor eax, eax
loc_005FBF56:
    Push(c, 0x0u);  // 005FBF56 push 0x00
    Push(c, c.eax);  // 005FBF58 push eax
    Push(c, c.esi);  // 005FBF59 push esi
    Push(c, 0x0u);  // 005FBF5A push 0x00
    Push(c, 0x0u);  // 005FBF5C push 0x00
    Push(c, 0x0u);  // 005FBF5E push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FBF66);  // 005FBF60 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005FBF66 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005FBF6B add esp, 0x18
    if (c.eax != 0) {  // 005FBF70 jz 0x005FBF77
        c.eax = c.eax + 0x4u;  // 005FBF72 add eax, 0x04
        goto loc_005FBF79;  // 005FBF75 jmp 0x005FBF79
    }
    c.eax = 0u;  // 005FBF77 xor eax, eax
loc_005FBF79:
    c.esi = R32(c.eax);  // 005FBF79 mov esi, [eax]
    Push(c, 0xCu);  // 005FBF7B push 0x0C
    CallAt(c, R32(0x922928u), 0x005FBF83);  // 005FBF7D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FBF83 add esp, 0x04
    if (c.eax != 0) {  // 005FBF88 jz 0x005FBF9C
        W32(c.eax, 0x7F5BA0u);  // 005FBF8A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5C18D0u);  // 005FBF90 mov dword ptr [eax+0x04], 0x5C18D0
        W32(c.eax + 0x8u, c.esi);  // 005FBF97 mov [eax+0x08], esi
        goto loc_005FBF9E;  // 005FBF9A jmp 0x005FBF9E
    }
    c.eax = 0u;  // 005FBF9C xor eax, eax
loc_005FBF9E:
    Push(c, 0x0u);  // 005FBF9E push 0x00
    Push(c, c.eax);  // 005FBFA0 push eax
    Push(c, c.esi);  // 005FBFA1 push esi
    Push(c, 0x0u);  // 005FBFA2 push 0x00
    Push(c, 0x0u);  // 005FBFA4 push 0x00
    Push(c, 0x0u);  // 005FBFA6 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FBFAE);  // 005FBFA8 call [0x0092216C]
    c.ecx = R32(c.esp + 0x2Cu);  // 005FBFAE mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x18u;  // 005FBFB2 add esp, 0x18
    c.edi = Pop(c);  // 005FBFB5 pop edi
    c.esi = Pop(c);  // 005FBFB6 pop esi
    c.ebp = Pop(c);  // 005FBFB7 pop ebp
    W32(c.fs_base, c.ecx);  // 005FBFB8 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005FBFBF pop ebx
    c.esp = c.esp + 0x10u;  // 005FBFC0 add esp, 0x10
    return Ret(c);  // 005FBFC3 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(005B9000) { decomp::BroLvl_gela_AllClearLines_Wait_5B9000(ctx); }
DECOMP_FUNC(005B96F0) { decomp::BroLvl_gela_Wait_5B96F0(ctx); }
DECOMP_FUNC(005B9E90) { decomp::BroLvl_gela_Wait_5B9E90(ctx); }
DECOMP_FUNC(005C9560) { decomp::BroLvl_gela_Event1FuelDock_WaitFramesLoop_5C9560(ctx); }
DECOMP_FUNC(005CA169) { decomp::BroLvl_gela_Event1DukwLanding_WaitTillLoop_5CA169(ctx); }
DECOMP_FUNC(005CA700) { decomp::BroLvl_gela_Event2MgNest1_WaitTillLoop_5CA700(ctx); }
DECOMP_FUNC(005CA79D) { decomp::BroLvl_gela_Event2MgNest1_WaitTillLoop_5CA79D(ctx); }
DECOMP_FUNC(005CAC20) { decomp::BroLvl_gela_Event2MgNest2_WaitTillLoop_5CAC20(ctx); }
DECOMP_FUNC(005CC390) { decomp::BroLvl_gela_Event2Exit_WaitTillLoop_5CC390(ctx); }
DECOMP_FUNC(005D2A60) { decomp::BroLvl_gela_Event9Kilgore_WaitNotify_5D2A60(ctx); }
DECOMP_FUNC(005E6950) { decomp::BroLvl_gela_Event8TankWayBack_WaitTill_5E6950(ctx); }
DECOMP_FUNC(005E9170) { decomp::BroLvl_gela_Event0Cruisers_WaitFramesLoop_5E9170(ctx); }
DECOMP_FUNC(005F5D70) { decomp::BroLvl_gela_TillmanDialogue_WaitLoop_5F5D70(ctx); }
DECOMP_FUNC(005F8BC0) { decomp::BroLvl_gela_Event3PillboxB_WaitTillLoop_5F8BC0(ctx); }
DECOMP_FUNC(005FBA30) { decomp::BroLvl_gela_SkipToEvent10_WaitTillLoop_5FBA30(ctx); }
