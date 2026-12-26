// script / TUNISIA mission section, agent 2 round 34: tunisia level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_tunisia_Default_4C9E9556_PlaySound_smk_trail_thick_lg_black_a (004B42C5): calls ScrField_Default_4C9E9556 ("smk_trail_thick_lg_black_a"), the script interface's GScr_PlaySound, the script interface's Scr_RandomFloat, Scr_Wait, the script interface's GScr_GetTime; in an SEH frame, its script strings released
void BroLvl_tunisia_Default_4C9E9556_PlaySound_smk_trail_thick_lg_black_a(X86Context& c) {
    c.esp = c.esp;  // 004B42C5 lea esp, [esp]
    c.esp = c.esp;  // 004B42CC lea esp, [esp]
loc_004B42D0:
    Push(c, 0x7FCF04u);  // 004B42D0 push 0x7FCF04
    c.ecx = c.esp + 0x1Cu;  // 004B42D5 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004B42DE);  // 004B42D9 call 0x0011EB50
    Push(c, c.ecx);  // 004B42DE push ecx
    c.eax = c.esp;  // 004B42DF mov eax, esp
    W32(c.esp + 0x60u, c.edi);  // 004B42E1 mov [esp+0x60], edi
    W32(c.esp + 0x68u, c.esp);  // 004B42E5 mov [esp+0x68], esp
    W32(c.eax, c.esi);  // 004B42E9 mov [eax], esi
    CallAt(c, 0x0012A050, 0x004B42F0);  // 004B42EB call 0x0012A050
    c.eax = R32(c.eax);  // 004B42F0 mov eax, [eax]
    Push(c, 0x0u);  // 004B42F2 push 0x00
    Push(c, 0x0u);  // 004B42F4 push 0x00
    Push(c, 0x0u);  // 004B42F6 push 0x00
    c.edx = c.esp + 0x28u;  // 004B42F8 lea edx, [esp+0x28]
    Push(c, c.edx);  // 004B42FC push edx
    Push(c, c.eax);  // 004B42FD push eax
    CallAt(c, R32(0x9221DCu), 0x004B4304);  // 004B42FE call [0x009221DC]
    c.esp = c.esp + 0x18u;  // 004B4304 add esp, 0x18
    c.ecx = c.esp + 0x18u;  // 004B4307 lea ecx, [esp+0x18]
    W32(c.esp + 0x5Cu, c.ebx);  // 004B430B mov [esp+0x5C], ebx
    CallAt(c, 0x0011D640, 0x004B4314);  // 004B430F call 0x0011D640
    Push(c, 0x3E99999Au);  // 004B4314 push 0x3E99999A
    CallAt(c, R32(0x922230u), 0x004B431F);  // 004B4319 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EBF8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 004B431F fadd [0x0083EBF8]
    FstpF(c, c.esp);  // 004B4325 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x004B432D);  // 004B4328 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004B432D add esp, 0x04
    CallAt(c, R32(0x9223C4u), 0x004B4336);  // 004B4330 call [0x009223C4]
    if (int32_t(c.ebp) > int32_t(c.eax)) goto loc_004B42D0;  // 004B4338 jnle 0x004B42D0
    c.ecx = R32(c.esp + 0x54u);  // 004B433A mov ecx, [esp+0x54]
    c.edi = Pop(c);  // 004B433E pop edi
    c.esi = Pop(c);  // 004B433F pop esi
    c.ebp = Pop(c);  // 004B4340 pop ebp
    W32(c.fs_base, c.ecx);  // 004B4341 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004B4348 pop ebx
    c.esp = c.esp + 0x50u;  // 004B4349 add esp, 0x50
    return Ret(c);  // 004B434C ret
}

// BroLvl_tunisia_Default_4C9E9556_PlaySound_smk_trail_thick_lg_black_a_4B7015 (004B7015): calls ScrField_Default_4C9E9556 ("smk_trail_thick_lg_black_a"), the script interface's GScr_PlaySound, the script interface's Scr_RandomFloat, Scr_Wait, the script interface's GScr_GetTime; in an SEH frame, its script strings released (the same code as BroLvl_tunisia_Default_4C9E9556_PlaySound_smk_trail_thick_lg_black_a, 0x004B42C5, of TUNISIA)
void BroLvl_tunisia_Default_4C9E9556_PlaySound_smk_trail_thick_lg_black_a_4B7015(X86Context& c) {
    c.esp = c.esp;  // 004B7015 lea esp, [esp]
    c.esp = c.esp;  // 004B701C lea esp, [esp]
loc_004B7020:
    Push(c, 0x7FCF04u);  // 004B7020 push 0x7FCF04
    c.ecx = c.esp + 0x1Cu;  // 004B7025 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004B702E);  // 004B7029 call 0x0011EB50
    Push(c, c.ecx);  // 004B702E push ecx
    c.eax = c.esp;  // 004B702F mov eax, esp
    W32(c.esp + 0x60u, c.edi);  // 004B7031 mov [esp+0x60], edi
    W32(c.esp + 0x68u, c.esp);  // 004B7035 mov [esp+0x68], esp
    W32(c.eax, c.esi);  // 004B7039 mov [eax], esi
    CallAt(c, 0x0012A050, 0x004B7040);  // 004B703B call 0x0012A050
    c.eax = R32(c.eax);  // 004B7040 mov eax, [eax]
    Push(c, 0x0u);  // 004B7042 push 0x00
    Push(c, 0x0u);  // 004B7044 push 0x00
    Push(c, 0x0u);  // 004B7046 push 0x00
    c.edx = c.esp + 0x28u;  // 004B7048 lea edx, [esp+0x28]
    Push(c, c.edx);  // 004B704C push edx
    Push(c, c.eax);  // 004B704D push eax
    CallAt(c, R32(0x9221DCu), 0x004B7054);  // 004B704E call [0x009221DC]
    c.esp = c.esp + 0x18u;  // 004B7054 add esp, 0x18
    c.ecx = c.esp + 0x18u;  // 004B7057 lea ecx, [esp+0x18]
    W32(c.esp + 0x5Cu, c.ebx);  // 004B705B mov [esp+0x5C], ebx
    CallAt(c, 0x0011D640, 0x004B7064);  // 004B705F call 0x0011D640
    Push(c, 0x3E99999Au);  // 004B7064 push 0x3E99999A
    CallAt(c, R32(0x922230u), 0x004B706F);  // 004B7069 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EBF8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 004B706F fadd [0x0083EBF8]
    FstpF(c, c.esp);  // 004B7075 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x004B707D);  // 004B7078 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004B707D add esp, 0x04
    CallAt(c, R32(0x9223C4u), 0x004B7086);  // 004B7080 call [0x009223C4]
    if (int32_t(c.ebp) > int32_t(c.eax)) goto loc_004B7020;  // 004B7088 jnle 0x004B7020
    c.ecx = R32(c.esp + 0x54u);  // 004B708A mov ecx, [esp+0x54]
    c.edi = Pop(c);  // 004B708E pop edi
    c.esi = Pop(c);  // 004B708F pop esi
    c.ebp = Pop(c);  // 004B7090 pop ebp
    W32(c.fs_base, c.ecx);  // 004B7091 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004B7098 pop ebx
    c.esp = c.esp + 0x50u;  // 004B7099 add esp, 0x50
    return Ret(c);  // 004B709C ret
}

// Bro_tunisia__event2_DestroyGarage_a (004BB490): calls Scr_HashName ("tunisia::event2_DestroyGarage_a"), the script interface's GScr_GetEntVar, BroLvl_tunisia_PlayBuildingExplodeSounds ("event2_garagedust_a"), Scr_Wait, BroScr_Exploder
void Bro_tunisia__event2_DestroyGarage_a(X86Context& c) {
    Push(c, c.ecx);  // 004BB490 push ecx
    c.eax = c.esp;  // 004BB491 lea eax, [esp]
    Push(c, 0x7FD808u);  // 004BB494 push 0x7FD808
    Push(c, c.eax);  // 004BB499 push eax
    CallAt(c, 0x0011D890, 0x004BB49F);  // 004BB49A call 0x0011D890
    c.eax = R32(c.eax);  // 004BB49F mov eax, [eax]
    c.ecx = R32(c.esp + 0x10u);  // 004BB4A1 mov ecx, [esp+0x10]
    Push(c, c.eax);  // 004BB4A5 push eax
    Push(c, 0xE2A210CFu);  // 004BB4A6 push 0xE2A210CF
    Push(c, c.ecx);  // 004BB4AB push ecx
    CallAt(c, R32(0x9221C0u), 0x004BB4B2);  // 004BB4AC call [0x009221C0]
    c.esp = c.esp + 0x10u;  // 004BB4B2 add esp, 0x10
    c.ecx = c.esp;  // 004BB4B5 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 004BB4B7 mov [esp+0x04], esp
    Push(c, 0x7FD7F4u);  // 004BB4BB push 0x7FD7F4
    CallAt(c, 0x0011EB50, 0x004BB4C5);  // 004BB4C0 call 0x0011EB50
    CallAt(c, 0x004B8370, 0x004BB4CA);  // 004BB4C5 call 0x004B8370
    Push(c, 0x3E4CCCCDu);  // 004BB4CA push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x004BB4D4);  // 004BB4CF call 0x0011E4F0
    c.eax = R32(0x921D6Cu);  // 004BB4D4 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004BB4D9 add esp, 0x08
    if (c.eax != 0) {  // 004BB4DE jz 0x004BB4E5
        c.eax = c.eax + 0x4u;  // 004BB4E0 add eax, 0x04
        goto loc_004BB4E7;  // 004BB4E3 jmp 0x004BB4E7
    }
    c.eax = 0u;  // 004BB4E5 xor eax, eax
loc_004BB4E7:
    Push(c, c.ecx);  // 004BB4E7 push ecx
    c.ecx = c.esp;  // 004BB4E8 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 004BB4EA mov [esp+0x04], esp
    W32(c.ecx, 0xFAu);  // 004BB4EE mov dword ptr [ecx], 0xFA
    c.edx = R32(c.eax);  // 004BB4F4 mov edx, [eax]
    Push(c, c.ecx);  // 004BB4F6 push ecx
    c.ecx = c.esp;  // 004BB4F7 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 004BB4F9 mov [esp+0x08], esp
    W32(c.ecx, c.edx);  // 004BB4FD mov [ecx], edx
    CallAt(c, 0x001A9BF0, 0x004BB504);  // 004BB4FF call 0x001A9BF0
    c.esp = c.esp + 0xCu;  // 004BB504 add esp, 0x0C
    return Ret(c);  // 004BB507 ret
}

// Bro_tunisia2__event3_DestroyNorthBuilding (004BCF40): calls Scr_HashName ("tunisia2::event3_DestroyNorthBuilding"), the script interface's GScr_GetEntVar, BroLvl_tunisia_PlayBuildingExplodeSounds ("event3_northbuilding_dust"), Scr_Wait, BroScr_Exploder
void Bro_tunisia2__event3_DestroyNorthBuilding(X86Context& c) {
    Push(c, c.ecx);  // 004BCF40 push ecx
    c.eax = c.esp;  // 004BCF41 lea eax, [esp]
    Push(c, 0x7FDBECu);  // 004BCF44 push 0x7FDBEC
    Push(c, c.eax);  // 004BCF49 push eax
    CallAt(c, 0x0011D890, 0x004BCF4F);  // 004BCF4A call 0x0011D890
    c.eax = R32(c.eax);  // 004BCF4F mov eax, [eax]
    c.ecx = R32(c.esp + 0x10u);  // 004BCF51 mov ecx, [esp+0x10]
    Push(c, c.eax);  // 004BCF55 push eax
    Push(c, 0xE2A210CFu);  // 004BCF56 push 0xE2A210CF
    Push(c, c.ecx);  // 004BCF5B push ecx
    CallAt(c, R32(0x9221C0u), 0x004BCF62);  // 004BCF5C call [0x009221C0]
    c.esp = c.esp + 0x10u;  // 004BCF62 add esp, 0x10
    c.ecx = c.esp;  // 004BCF65 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 004BCF67 mov [esp+0x04], esp
    Push(c, 0x7FDBD0u);  // 004BCF6B push 0x7FDBD0
    CallAt(c, 0x0011EB50, 0x004BCF75);  // 004BCF70 call 0x0011EB50
    CallAt(c, 0x004B8370, 0x004BCF7A);  // 004BCF75 call 0x004B8370
    Push(c, 0x3E4CCCCDu);  // 004BCF7A push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x004BCF84);  // 004BCF7F call 0x0011E4F0
    c.eax = R32(0x921D6Cu);  // 004BCF84 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004BCF89 add esp, 0x08
    if (c.eax != 0) {  // 004BCF8E jz 0x004BCF95
        c.eax = c.eax + 0x4u;  // 004BCF90 add eax, 0x04
        goto loc_004BCF97;  // 004BCF93 jmp 0x004BCF97
    }
    c.eax = 0u;  // 004BCF95 xor eax, eax
loc_004BCF97:
    Push(c, c.ecx);  // 004BCF97 push ecx
    c.ecx = c.esp;  // 004BCF98 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 004BCF9A mov [esp+0x04], esp
    W32(c.ecx, 0x132u);  // 004BCF9E mov dword ptr [ecx], 0x132
    c.edx = R32(c.eax);  // 004BCFA4 mov edx, [eax]
    Push(c, c.ecx);  // 004BCFA6 push ecx
    c.ecx = c.esp;  // 004BCFA7 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 004BCFA9 mov [esp+0x08], esp
    W32(c.ecx, c.edx);  // 004BCFAD mov [ecx], edx
    CallAt(c, 0x001A9BF0, 0x004BCFB4);  // 004BCFAF call 0x001A9BF0
    c.esp = c.esp + 0xCu;  // 004BCFB4 add esp, 0x0C
    return Ret(c);  // 004BCFB7 ret
}

// Bro_tunisia2__event5_DestroyRubbleB (004BD040): calls Scr_HashName ("tunisia2::event5_DestroyRubbleB"), the script interface's GScr_GetEntVar, BroLvl_tunisia_PlayBuildingExplodeSounds ("event5_RubbleB_dust"), Scr_Wait, BroScr_Exploder
void Bro_tunisia2__event5_DestroyRubbleB(X86Context& c) {
    Push(c, c.ecx);  // 004BD040 push ecx
    c.eax = c.esp;  // 004BD041 lea eax, [esp]
    Push(c, 0x7FDC5Cu);  // 004BD044 push 0x7FDC5C
    Push(c, c.eax);  // 004BD049 push eax
    CallAt(c, 0x0011D890, 0x004BD04F);  // 004BD04A call 0x0011D890
    c.eax = R32(c.eax);  // 004BD04F mov eax, [eax]
    c.ecx = R32(c.esp + 0x10u);  // 004BD051 mov ecx, [esp+0x10]
    Push(c, c.eax);  // 004BD055 push eax
    Push(c, 0xE2A210CFu);  // 004BD056 push 0xE2A210CF
    Push(c, c.ecx);  // 004BD05B push ecx
    CallAt(c, R32(0x9221C0u), 0x004BD062);  // 004BD05C call [0x009221C0]
    c.esp = c.esp + 0x10u;  // 004BD062 add esp, 0x10
    c.ecx = c.esp;  // 004BD065 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 004BD067 mov [esp+0x04], esp
    Push(c, 0x7FDC48u);  // 004BD06B push 0x7FDC48
    CallAt(c, 0x0011EB50, 0x004BD075);  // 004BD070 call 0x0011EB50
    CallAt(c, 0x004B8370, 0x004BD07A);  // 004BD075 call 0x004B8370
    Push(c, 0x3E4CCCCDu);  // 004BD07A push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x004BD084);  // 004BD07F call 0x0011E4F0
    c.eax = R32(0x921D6Cu);  // 004BD084 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004BD089 add esp, 0x08
    if (c.eax != 0) {  // 004BD08E jz 0x004BD095
        c.eax = c.eax + 0x4u;  // 004BD090 add eax, 0x04
        goto loc_004BD097;  // 004BD093 jmp 0x004BD097
    }
    c.eax = 0u;  // 004BD095 xor eax, eax
loc_004BD097:
    Push(c, c.ecx);  // 004BD097 push ecx
    c.ecx = c.esp;  // 004BD098 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 004BD09A mov [esp+0x04], esp
    W32(c.ecx, 0x1F5u);  // 004BD09E mov dword ptr [ecx], 0x1F5
    c.edx = R32(c.eax);  // 004BD0A4 mov edx, [eax]
    Push(c, c.ecx);  // 004BD0A6 push ecx
    c.ecx = c.esp;  // 004BD0A7 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 004BD0A9 mov [esp+0x08], esp
    W32(c.ecx, c.edx);  // 004BD0AD mov [ecx], edx
    CallAt(c, 0x001A9BF0, 0x004BD0B4);  // 004BD0AF call 0x001A9BF0
    c.esp = c.esp + 0xCu;  // 004BD0B4 add esp, 0x0C
    return Ret(c);  // 004BD0B7 ret
}

// Bro_tunisia2__event4_DestroyPanzer1Wall (004BD140): calls Scr_HashName ("tunisia2::event4_DestroyPanzer1Wall"), the script interface's GScr_GetEntVar, BroLvl_tunisia_PlayBuildingExplodeSounds ("event4_panzer1_dust"), Scr_Wait, BroScr_Exploder
void Bro_tunisia2__event4_DestroyPanzer1Wall(X86Context& c) {
    Push(c, c.ecx);  // 004BD140 push ecx
    c.eax = c.esp;  // 004BD141 lea eax, [esp]
    Push(c, 0x7FDCDCu);  // 004BD144 push 0x7FDCDC
    Push(c, c.eax);  // 004BD149 push eax
    CallAt(c, 0x0011D890, 0x004BD14F);  // 004BD14A call 0x0011D890
    c.eax = R32(c.eax);  // 004BD14F mov eax, [eax]
    c.ecx = R32(c.esp + 0x10u);  // 004BD151 mov ecx, [esp+0x10]
    Push(c, c.eax);  // 004BD155 push eax
    Push(c, 0xE2A210CFu);  // 004BD156 push 0xE2A210CF
    Push(c, c.ecx);  // 004BD15B push ecx
    CallAt(c, R32(0x9221C0u), 0x004BD162);  // 004BD15C call [0x009221C0]
    c.esp = c.esp + 0x10u;  // 004BD162 add esp, 0x10
    c.ecx = c.esp;  // 004BD165 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 004BD167 mov [esp+0x04], esp
    Push(c, 0x7FDCC8u);  // 004BD16B push 0x7FDCC8
    CallAt(c, 0x0011EB50, 0x004BD175);  // 004BD170 call 0x0011EB50
    CallAt(c, 0x004B8370, 0x004BD17A);  // 004BD175 call 0x004B8370
    Push(c, 0x3E4CCCCDu);  // 004BD17A push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x004BD184);  // 004BD17F call 0x0011E4F0
    c.eax = R32(0x921D6Cu);  // 004BD184 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004BD189 add esp, 0x08
    if (c.eax != 0) {  // 004BD18E jz 0x004BD195
        c.eax = c.eax + 0x4u;  // 004BD190 add eax, 0x04
        goto loc_004BD197;  // 004BD193 jmp 0x004BD197
    }
    c.eax = 0u;  // 004BD195 xor eax, eax
loc_004BD197:
    Push(c, c.ecx);  // 004BD197 push ecx
    c.ecx = c.esp;  // 004BD198 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 004BD19A mov [esp+0x04], esp
    W32(c.ecx, 0x19Au);  // 004BD19E mov dword ptr [ecx], 0x19A
    c.edx = R32(c.eax);  // 004BD1A4 mov edx, [eax]
    Push(c, c.ecx);  // 004BD1A6 push ecx
    c.ecx = c.esp;  // 004BD1A7 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 004BD1A9 mov [esp+0x08], esp
    W32(c.ecx, c.edx);  // 004BD1AD mov [ecx], edx
    CallAt(c, 0x001A9BF0, 0x004BD1B4);  // 004BD1AF call 0x001A9BF0
    c.esp = c.esp + 0xCu;  // 004BD1B4 add esp, 0x0C
    return Ret(c);  // 004BD1B7 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004B42C5) { decomp::BroLvl_tunisia_Default_4C9E9556_PlaySound_smk_trail_thick_lg_black_a(ctx); }
DECOMP_FUNC(004B7015) { decomp::BroLvl_tunisia_Default_4C9E9556_PlaySound_smk_trail_thick_lg_black_a_4B7015(ctx); }
DECOMP_FUNC(004BB490) { decomp::Bro_tunisia__event2_DestroyGarage_a(ctx); }
DECOMP_FUNC(004BCF40) { decomp::Bro_tunisia2__event3_DestroyNorthBuilding(ctx); }
DECOMP_FUNC(004BD040) { decomp::Bro_tunisia2__event5_DestroyRubbleB(ctx); }
DECOMP_FUNC(004BD140) { decomp::Bro_tunisia2__event4_DestroyPanzer1Wall(ctx); }
