// script / TUNISIA mission section, agent 1 round 84: tunisia level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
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

// BroLvl_tunisia_WaitTill_4CC810 (004CC810): a piece of FUN_004cc5a0 (+0x270); the texts active, done; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill, Scr_WaitTillArgsNoFlag, BroLvl_tunisia_Event2DkramerNodes; the script interface's 0x9222B0, 0x9222D0, 0x9222D4, 0x922928, 0x92216C, 0x9222BC, 0x9222CC, 0x9221A4; an SEH frame
void BroLvl_tunisia_WaitTill_4CC810(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 004CC810 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004CC816 push 0xFFFFFFFF
    Push(c, 0x344D9Cu);  // 004CC818 push 0x344D9C
    Push(c, c.eax);  // 004CC81D push eax
    c.eax = R32(0x921D6Cu);  // 004CC81E mov eax, [0x00921D6C]
    W32(c.fs_base, c.esp);  // 004CC823 mov fs:[0x00000000], esp
    c.eax = R32(c.eax + 0x8E8u);  // 004CC82A mov eax, [eax+0x8E8]
    c.ecx = 0u;  // 004CC830 xor ecx, ecx
    c.esp = c.esp - 0x14u;  // 004CC832 sub esp, 0x14
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x1u)) ? 1u : 0u);  // 004CC838 setl cl
    Push(c, c.esi);  // 004CC83B push esi
    Push(c, c.edi);  // 004CC83C push edi
    c.eax = c.ecx;  // 004CC83D mov eax, ecx
    ua = c.eax;
    c.ecx = c.esp + 0x8u;  // 004CC841 lea ecx, [esp+0x08]
    if (ua == 0) goto loc_004CC964;  // 004CC845 jz 0x004CC964
    Push(c, 0x83AECCu);  // 004CC84B push 0x83AECC
    CallAt(c, 0x0011EB50, 0x004CC855);  // 004CC850 call 0x0011EB50
    Push(c, 0xCE57E2F5u);  // 004CC855 push 0xCE57E2F5
    c.edx = c.esp + 0xCu;  // 004CC85A lea edx, [esp+0x0C]
    Push(c, c.edx);  // 004CC85E push edx
    Push(c, 0x0u);  // 004CC85F push 0x00
    W32(c.esp + 0x30u, 0x0u);  // 004CC861 mov dword ptr [esp+0x30], 0x00
    CallAt(c, R32(0x9222B0u), 0x004CC86F);  // 004CC869 call [0x009222B0]
    c.esi = c.esi | 0xFFFFFFFFu;  // 004CC86F or esi, 0xFFFFFFFF
    c.esp = c.esp + 0xCu;  // 004CC872 add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 004CC875 lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.esi);  // 004CC879 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x004CC882);  // 004CC87D call 0x0011D640
    Push(c, 0x0u);  // 004CC882 push 0x00
    CallAt(c, R32(0x9222D0u), 0x004CC88A);  // 004CC884 call [0x009222D0]
    Push(c, 0x0u);  // 004CC88A push 0x00
    CallAt(c, R32(0x9222D4u), 0x004CC892);  // 004CC88C call [0x009222D4]
    c.eax = R32(0x921D6Cu);  // 004CC892 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004CC897 add esp, 0x08
    if (c.eax != 0) {  // 004CC89C jz 0x004CC8A3
        c.eax = c.eax + 0x4u;  // 004CC89E add eax, 0x04
        goto loc_004CC8A5;  // 004CC8A1 jmp 0x004CC8A5
    }
    c.eax = 0u;  // 004CC8A3 xor eax, eax
loc_004CC8A5:
    c.edi = R32(c.eax);  // 004CC8A5 mov edi, [eax]
    Push(c, 0xCu);  // 004CC8A7 push 0x0C
    CallAt(c, R32(0x922928u), 0x004CC8AF);  // 004CC8A9 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004CC8AF add esp, 0x04
    if (c.eax != 0) {  // 004CC8B4 jz 0x004CC8C8
        W32(c.eax, 0x7F5BA0u);  // 004CC8B6 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4B49C0u);  // 004CC8BC mov dword ptr [eax+0x04], 0x4B49C0
        W32(c.eax + 0x8u, c.edi);  // 004CC8C3 mov [eax+0x08], edi
        goto loc_004CC8CA;  // 004CC8C6 jmp 0x004CC8CA
    }
    c.eax = 0u;  // 004CC8C8 xor eax, eax
loc_004CC8CA:
    Push(c, 0x0u);  // 004CC8CA push 0x00
    Push(c, c.eax);  // 004CC8CC push eax
    Push(c, c.edi);  // 004CC8CD push edi
    Push(c, 0x0u);  // 004CC8CE push 0x00
    Push(c, 0x0u);  // 004CC8D0 push 0x00
    Push(c, 0x0u);  // 004CC8D2 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004CC8DA);  // 004CC8D4 call [0x0092216C]
    c.eax = R32(0x921D6Cu);  // 004CC8DA mov eax, [0x00921D6C]
    c.esp = c.esp + 0x18u;  // 004CC8DF add esp, 0x18
    if (c.eax != 0) {  // 004CC8E4 jz 0x004CC8EB
        c.ecx = c.eax + 0x4u;  // 004CC8E6 lea ecx, [eax+0x04]
        goto loc_004CC8ED;  // 004CC8E9 jmp 0x004CC8ED
    }
    c.ecx = 0u;  // 004CC8EB xor ecx, ecx
loc_004CC8ED:
    c.eax = 0x4BEBC305u;  // 004CC8ED mov eax, 0x4BEBC305
    Push(c, c.eax);  // 004CC8F2 push eax
    Push(c, c.ecx);  // 004CC8F3 push ecx
    c.ecx = R32(c.ecx);  // 004CC8F4 mov ecx, [ecx]
    c.eax = c.esp;  // 004CC8F6 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 004CC8F8 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 004CC8FC mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004CC903);  // 004CC8FE call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004CC903 add esp, 0x08
    Push(c, 0x83AE34u);  // 004CC906 push 0x83AE34
    c.ecx = c.esp + 0xCu;  // 004CC90B lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004CC914);  // 004CC90F call 0x0011EB50
    c.edx = c.esp + 0x8u;  // 004CC914 lea edx, [esp+0x08]
    Push(c, c.edx);  // 004CC918 push edx
    Push(c, 0x0u);  // 004CC919 push 0x00
    W32(c.esp + 0x2Cu, 0x1u);  // 004CC91B mov dword ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x9222BCu), 0x004CC929);  // 004CC923 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 004CC929 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 004CC92C lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.esi);  // 004CC930 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x004CC939);  // 004CC934 call 0x0011D640
    c.eax = R32(0x921D6Cu);  // 004CC939 mov eax, [0x00921D6C]
    if (c.eax != 0) {  // 004CC940 jz 0x004CC947
        c.eax = c.eax + 0x4u;  // 004CC942 add eax, 0x04
        goto loc_004CC949;  // 004CC945 jmp 0x004CC949
    }
    c.eax = 0u;  // 004CC947 xor eax, eax
loc_004CC949:
    c.eax = R32(c.eax);  // 004CC949 mov eax, [eax]
    c.ecx = 0xE0FB87F5u;  // 004CC94B mov ecx, 0xE0FB87F5
    Push(c, c.ecx);  // 004CC950 push ecx
    Push(c, c.ecx);  // 004CC951 push ecx
    c.ecx = c.esp;  // 004CC952 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 004CC954 mov [esp+0x10], esp
    W32(c.ecx, c.eax);  // 004CC958 mov [ecx], eax
    CallAt(c, 0x0011E570, 0x004CC95F);  // 004CC95A call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004CC95F add esp, 0x08
    goto loc_004CC99B;  // 004CC962 jmp 0x004CC99B
loc_004CC964:
    Push(c, 0x83AE34u);  // 004CC964 push 0x83AE34
    CallAt(c, 0x0011EB50, 0x004CC96E);  // 004CC969 call 0x0011EB50
    Push(c, 0xCE57E2F5u);  // 004CC96E push 0xCE57E2F5
    c.ecx = c.esp + 0xCu;  // 004CC973 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 004CC977 push ecx
    Push(c, 0x0u);  // 004CC978 push 0x00
    W32(c.esp + 0x30u, 0x2u);  // 004CC97A mov dword ptr [esp+0x30], 0x02
    CallAt(c, R32(0x9222B0u), 0x004CC988);  // 004CC982 call [0x009222B0]
    c.esi = c.esi | 0xFFFFFFFFu;  // 004CC988 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0xCu;  // 004CC98B add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 004CC98E lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.esi);  // 004CC992 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x004CC99B);  // 004CC996 call 0x0011D640
loc_004CC99B:
    c.edx = R32(0x921D6Cu);  // 004CC99B mov edx, [0x00921D6C]
    c.eax = R32(c.edx + 0x8E8u);  // 004CC9A1 mov eax, [edx+0x8E8]
    c.ecx = 0u;  // 004CC9A7 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x2u)) ? 1u : 0u);  // 004CC9AC setl cl
    c.eax = c.ecx;  // 004CC9AF mov eax, ecx
    ua = c.eax;
    c.ecx = c.esp + 0x8u;  // 004CC9B3 lea ecx, [esp+0x08]
    if (ua == 0) goto loc_004CCA95;  // 004CC9B7 jz 0x004CCA95
    Push(c, 0x83AECCu);  // 004CC9BD push 0x83AECC
    CallAt(c, 0x0011EB50, 0x004CC9C7);  // 004CC9C2 call 0x0011EB50
    Push(c, 0xCE57E2F4u);  // 004CC9C7 push 0xCE57E2F4
    c.edx = c.esp + 0xCu;  // 004CC9CC lea edx, [esp+0x0C]
    Push(c, c.edx);  // 004CC9D0 push edx
    Push(c, 0x1u);  // 004CC9D1 push 0x01
    W32(c.esp + 0x30u, 0x3u);  // 004CC9D3 mov dword ptr [esp+0x30], 0x03
    CallAt(c, R32(0x9222B0u), 0x004CC9E1);  // 004CC9DB call [0x009222B0]
    c.esp = c.esp + 0xCu;  // 004CC9E1 add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 004CC9E4 lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.esi);  // 004CC9E8 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x004CC9F1);  // 004CC9EC call 0x0011D640
    Push(c, 0x1u);  // 004CC9F1 push 0x01
    CallAt(c, R32(0x9222D0u), 0x004CC9F9);  // 004CC9F3 call [0x009222D0]
    c.eax = R32(0x921D6Cu);  // 004CC9F9 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x4u;  // 004CC9FE add esp, 0x04
    if (c.eax != 0) {  // 004CCA03 jz 0x004CCA0A
        c.eax = c.eax + 0x4u;  // 004CCA05 add eax, 0x04
        goto loc_004CCA0C;  // 004CCA08 jmp 0x004CCA0C
    }
    c.eax = 0u;  // 004CCA0A xor eax, eax
loc_004CCA0C:
    c.edi = R32(c.eax);  // 004CCA0C mov edi, [eax]
    Push(c, 0xCu);  // 004CCA0E push 0x0C
    CallAt(c, R32(0x922928u), 0x004CCA16);  // 004CCA10 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004CCA16 add esp, 0x04
    if (c.eax != 0) {  // 004CCA1B jz 0x004CCA2F
        W32(c.eax, 0x7F5BA0u);  // 004CCA1D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4C0FA0u);  // 004CCA23 mov dword ptr [eax+0x04], 0x4C0FA0
        W32(c.eax + 0x8u, c.edi);  // 004CCA2A mov [eax+0x08], edi
        goto loc_004CCA31;  // 004CCA2D jmp 0x004CCA31
    }
    c.eax = 0u;  // 004CCA2F xor eax, eax
loc_004CCA31:
    Push(c, 0x0u);  // 004CCA31 push 0x00
    Push(c, c.eax);  // 004CCA33 push eax
    Push(c, c.edi);  // 004CCA34 push edi
    Push(c, 0x0u);  // 004CCA35 push 0x00
    Push(c, 0x0u);  // 004CCA37 push 0x00
    Push(c, 0x0u);  // 004CCA39 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004CCA41);  // 004CCA3B call [0x0092216C]
    c.eax = R32(0x921D6Cu);  // 004CCA41 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x18u;  // 004CCA46 add esp, 0x18
    if (c.eax != 0) {  // 004CCA4B jz 0x004CCA52
        c.ecx = c.eax + 0x4u;  // 004CCA4D lea ecx, [eax+0x04]
        goto loc_004CCA54;  // 004CCA50 jmp 0x004CCA54
    }
    c.ecx = 0u;  // 004CCA52 xor ecx, ecx
loc_004CCA54:
    c.eax = 0x4BEBE305u;  // 004CCA54 mov eax, 0x4BEBE305
    Push(c, c.eax);  // 004CCA59 push eax
    Push(c, c.ecx);  // 004CCA5A push ecx
    c.ecx = R32(c.ecx);  // 004CCA5B mov ecx, [ecx]
    c.eax = c.esp;  // 004CCA5D mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 004CCA5F mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 004CCA63 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004CCA6A);  // 004CCA65 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004CCA6A add esp, 0x08
    Push(c, 0x83AE34u);  // 004CCA6D push 0x83AE34
    c.ecx = c.esp + 0xCu;  // 004CCA72 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004CCA7B);  // 004CCA76 call 0x0011EB50
    c.edx = c.esp + 0x8u;  // 004CCA7B lea edx, [esp+0x08]
    Push(c, c.edx);  // 004CCA7F push edx
    Push(c, 0x1u);  // 004CCA80 push 0x01
    W32(c.esp + 0x2Cu, 0x4u);  // 004CCA82 mov dword ptr [esp+0x2C], 0x04
    CallAt(c, R32(0x9222BCu), 0x004CCA90);  // 004CCA8A call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 004CCA90 add esp, 0x08
    goto loc_004CCABC;  // 004CCA93 jmp 0x004CCABC
loc_004CCA95:
    Push(c, 0x83AE34u);  // 004CCA95 push 0x83AE34
    CallAt(c, 0x0011EB50, 0x004CCA9F);  // 004CCA9A call 0x0011EB50
    Push(c, 0xCE57E2F4u);  // 004CCA9F push 0xCE57E2F4
    c.eax = c.esp + 0xCu;  // 004CCAA4 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 004CCAA8 push eax
    Push(c, 0x1u);  // 004CCAA9 push 0x01
    W32(c.esp + 0x30u, 0x5u);  // 004CCAAB mov dword ptr [esp+0x30], 0x05
    CallAt(c, R32(0x9222B0u), 0x004CCAB9);  // 004CCAB3 call [0x009222B0]
    c.esp = c.esp + 0xCu;  // 004CCAB9 add esp, 0x0C
loc_004CCABC:
    c.ecx = c.esp + 0x8u;  // 004CCABC lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.esi);  // 004CCAC0 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x004CCAC9);  // 004CCAC4 call 0x0011D640
    c.ecx = R32(0x921D6Cu);  // 004CCAC9 mov ecx, [0x00921D6C]
    c.eax = R32(c.ecx + 0x8E8u);  // 004CCACF mov eax, [ecx+0x8E8]
    c.edx = 0u;  // 004CCAD5 xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(0x3u)) ? 1u : 0u);  // 004CCADA setl dl
    c.ecx = c.esp + 0x8u;  // 004CCADD lea ecx, [esp+0x08]
    c.eax = c.edx;  // 004CCAE1 mov eax, edx
    if (c.eax == 0) goto loc_004CCE69;  // 004CCAE5 jz 0x004CCE69
    Push(c, 0x83AECCu);  // 004CCAEB push 0x83AECC
    CallAt(c, 0x0011EB50, 0x004CCAF5);  // 004CCAF0 call 0x0011EB50
    Push(c, 0xCE57E2F7u);  // 004CCAF5 push 0xCE57E2F7
    c.eax = c.esp + 0xCu;  // 004CCAFA lea eax, [esp+0x0C]
    Push(c, c.eax);  // 004CCAFE push eax
    Push(c, 0x2u);  // 004CCAFF push 0x02
    W32(c.esp + 0x30u, 0x6u);  // 004CCB01 mov dword ptr [esp+0x30], 0x06
    CallAt(c, R32(0x9222B0u), 0x004CCB0F);  // 004CCB09 call [0x009222B0]
    c.esp = c.esp + 0xCu;  // 004CCB0F add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 004CCB12 lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.esi);  // 004CCB16 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x004CCB1F);  // 004CCB1A call 0x0011D640
    Push(c, 0x2u);  // 004CCB1F push 0x02
    CallAt(c, R32(0x9222D0u), 0x004CCB27);  // 004CCB21 call [0x009222D0]
    c.eax = R32(0x921D6Cu);  // 004CCB27 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x4u;  // 004CCB2C add esp, 0x04
    if (c.eax != 0) {  // 004CCB31 jz 0x004CCB38
        c.eax = c.eax + 0x4u;  // 004CCB33 add eax, 0x04
        goto loc_004CCB3A;  // 004CCB36 jmp 0x004CCB3A
    }
    c.eax = 0u;  // 004CCB38 xor eax, eax
loc_004CCB3A:
    c.edi = R32(c.eax);  // 004CCB3A mov edi, [eax]
    Push(c, 0xCu);  // 004CCB3C push 0x0C
    CallAt(c, R32(0x922928u), 0x004CCB44);  // 004CCB3E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004CCB44 add esp, 0x04
    if (c.eax != 0) {  // 004CCB49 jz 0x004CCB5D
        W32(c.eax, 0x7F5BA0u);  // 004CCB4B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4B4A30u);  // 004CCB51 mov dword ptr [eax+0x04], 0x4B4A30
        W32(c.eax + 0x8u, c.edi);  // 004CCB58 mov [eax+0x08], edi
        goto loc_004CCB5F;  // 004CCB5B jmp 0x004CCB5F
    }
    c.eax = 0u;  // 004CCB5D xor eax, eax
loc_004CCB5F:
    Push(c, 0x0u);  // 004CCB5F push 0x00
    Push(c, c.eax);  // 004CCB61 push eax
    Push(c, c.edi);  // 004CCB62 push edi
    Push(c, 0x0u);  // 004CCB63 push 0x00
    Push(c, 0x0u);  // 004CCB65 push 0x00
    Push(c, 0x0u);  // 004CCB67 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004CCB6F);  // 004CCB69 call [0x0092216C]
    c.eax = R32(0x921D6Cu);  // 004CCB6F mov eax, [0x00921D6C]
    c.esp = c.esp + 0x18u;  // 004CCB74 add esp, 0x18
    if (c.eax != 0) {  // 004CCB79 jz 0x004CCB80
        c.ecx = c.eax + 0x4u;  // 004CCB7B lea ecx, [eax+0x04]
        goto loc_004CCB82;  // 004CCB7E jmp 0x004CCB82
    }
    c.ecx = 0u;  // 004CCB80 xor ecx, ecx
loc_004CCB82:
    c.eax = 0x6A5EB257u;  // 004CCB82 mov eax, 0x6A5EB257
    Push(c, c.eax);  // 004CCB87 push eax
    Push(c, c.ecx);  // 004CCB88 push ecx
    c.ecx = R32(c.ecx);  // 004CCB89 mov ecx, [ecx]
    c.eax = c.esp;  // 004CCB8B mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 004CCB8D mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 004CCB91 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004CCB98);  // 004CCB93 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004CCB98 add esp, 0x08
    Push(c, 0x83AE34u);  // 004CCB9B push 0x83AE34
    c.ecx = c.esp + 0xCu;  // 004CCBA0 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004CCBA9);  // 004CCBA4 call 0x0011EB50
    c.edx = c.esp + 0x8u;  // 004CCBA9 lea edx, [esp+0x08]
    Push(c, c.edx);  // 004CCBAD push edx
    Push(c, 0x2u);  // 004CCBAE push 0x02
    W32(c.esp + 0x2Cu, 0x7u);  // 004CCBB0 mov dword ptr [esp+0x2C], 0x07
    CallAt(c, R32(0x9222BCu), 0x004CCBBE);  // 004CCBB8 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 004CCBBE add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 004CCBC1 lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.esi);  // 004CCBC5 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x004CCBCE);  // 004CCBC9 call 0x0011D640
    Push(c, 0x83AECCu);  // 004CCBCE push 0x83AECC
    c.ecx = c.esp + 0xCu;  // 004CCBD3 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004CCBDC);  // 004CCBD7 call 0x0011EB50
    Push(c, 0xCE57E2F6u);  // 004CCBDC push 0xCE57E2F6
    c.eax = c.esp + 0xCu;  // 004CCBE1 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 004CCBE5 push eax
    Push(c, 0x3u);  // 004CCBE6 push 0x03
    W32(c.esp + 0x30u, 0x8u);  // 004CCBE8 mov dword ptr [esp+0x30], 0x08
    CallAt(c, R32(0x9222B0u), 0x004CCBF6);  // 004CCBF0 call [0x009222B0]
    c.esp = c.esp + 0xCu;  // 004CCBF6 add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 004CCBF9 lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.esi);  // 004CCBFD mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x004CCC06);  // 004CCC01 call 0x0011D640
    Push(c, 0x3u);  // 004CCC06 push 0x03
    CallAt(c, R32(0x9222D0u), 0x004CCC0E);  // 004CCC08 call [0x009222D0]
    c.eax = R32(0x921D6Cu);  // 004CCC0E mov eax, [0x00921D6C]
    c.esp = c.esp + 0x4u;  // 004CCC13 add esp, 0x04
    if (c.eax != 0) {  // 004CCC18 jz 0x004CCC1F
        c.eax = c.eax + 0x4u;  // 004CCC1A add eax, 0x04
        goto loc_004CCC21;  // 004CCC1D jmp 0x004CCC21
    }
    c.eax = 0u;  // 004CCC1F xor eax, eax
loc_004CCC21:
    c.edi = R32(c.eax);  // 004CCC21 mov edi, [eax]
    Push(c, 0xCu);  // 004CCC23 push 0x0C
    CallAt(c, R32(0x922928u), 0x004CCC2B);  // 004CCC25 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004CCC2B add esp, 0x04
    if (c.eax != 0) {  // 004CCC30 jz 0x004CCC44
        W32(c.eax, 0x7F5BA0u);  // 004CCC32 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4C1190u);  // 004CCC38 mov dword ptr [eax+0x04], 0x4C1190
        W32(c.eax + 0x8u, c.edi);  // 004CCC3F mov [eax+0x08], edi
        goto loc_004CCC46;  // 004CCC42 jmp 0x004CCC46
    }
    c.eax = 0u;  // 004CCC44 xor eax, eax
loc_004CCC46:
    Push(c, 0x0u);  // 004CCC46 push 0x00
    Push(c, c.eax);  // 004CCC48 push eax
    Push(c, c.edi);  // 004CCC49 push edi
    Push(c, 0x0u);  // 004CCC4A push 0x00
    Push(c, 0x0u);  // 004CCC4C push 0x00
    Push(c, 0x0u);  // 004CCC4E push 0x00
    CallAt(c, R32(0x92216Cu), 0x004CCC56);  // 004CCC50 call [0x0092216C]
    c.eax = R32(0x921D6Cu);  // 004CCC56 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x18u;  // 004CCC5B add esp, 0x18
    if (c.eax != 0) {  // 004CCC60 jz 0x004CCC67
        c.edx = c.eax + 0x4u;  // 004CCC62 lea edx, [eax+0x04]
        goto loc_004CCC69;  // 004CCC65 jmp 0x004CCC69
    }
    c.edx = 0u;  // 004CCC67 xor edx, edx
loc_004CCC69:
    Push(c, c.ecx);  // 004CCC69 push ecx
    c.eax = c.esp;  // 004CCC6A mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004CCC6C mov [esp+0x0C], esp
    Push(c, c.ecx);  // 004CCC70 push ecx
    W32(c.eax, 0x0u);  // 004CCC71 mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 004CCC77 mov eax, esp
    W32(c.eax, 0x0u);  // 004CCC79 mov dword ptr [eax], 0x00
    W32(c.esp + 0x10u, c.esp);  // 004CCC7F mov [esp+0x10], esp
    c.eax = 0xE1DF2BE9u;  // 004CCC83 mov eax, 0xE1DF2BE9
    Push(c, c.eax);  // 004CCC88 push eax
    c.ecx = 0x9718510Au;  // 004CCC89 mov ecx, 0x9718510A
    Push(c, c.ecx);  // 004CCC8E push ecx
    Push(c, c.ecx);  // 004CCC8F push ecx
    c.ecx = R32(c.edx);  // 004CCC90 mov ecx, [edx]
    c.eax = c.esp;  // 004CCC92 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004CCC94 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 004CCC98 mov [eax], ecx
    CallAt(c, 0x0011E6D0, 0x004CCC9F);  // 004CCC9A call 0x0011E6D0
    c.esp = c.esp + 0x14u;  // 004CCC9F add esp, 0x14
    Push(c, 0x83AECCu);  // 004CCCA2 push 0x83AECC
    c.ecx = c.esp + 0xCu;  // 004CCCA7 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004CCCB0);  // 004CCCAB call 0x0011EB50
    c.edx = c.esp + 0x8u;  // 004CCCB0 lea edx, [esp+0x08]
    Push(c, c.edx);  // 004CCCB4 push edx
    Push(c, 0x2u);  // 004CCCB5 push 0x02
    W32(c.esp + 0x2Cu, 0x9u);  // 004CCCB7 mov dword ptr [esp+0x2C], 0x09
    CallAt(c, R32(0x9222BCu), 0x004CCCC5);  // 004CCCBF call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 004CCCC5 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 004CCCC8 lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.esi);  // 004CCCCC mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x004CCCD5);  // 004CCCD0 call 0x0011D640
    Push(c, 0x2u);  // 004CCCD5 push 0x02
    CallAt(c, R32(0x9222D0u), 0x004CCCDD);  // 004CCCD7 call [0x009222D0]
    c.esp = c.esp + 0x4u;  // 004CCCDD add esp, 0x04
    CallAt(c, 0x004B4AA0, 0x004CCCE5);  // 004CCCE0 call 0x004B4AA0
    c.eax = R32(0x921D6Cu);  // 004CCCE5 mov eax, [0x00921D6C]
    if (c.eax != 0) {  // 004CCCEC jz 0x004CCCF3
        c.eax = c.eax + 0x4u;  // 004CCCEE add eax, 0x04
        goto loc_004CCCF5;  // 004CCCF1 jmp 0x004CCCF5
    }
    c.eax = 0u;  // 004CCCF3 xor eax, eax
loc_004CCCF5:
    c.edi = R32(c.eax);  // 004CCCF5 mov edi, [eax]
    Push(c, 0xCu);  // 004CCCF7 push 0x0C
    CallAt(c, R32(0x922928u), 0x004CCCFF);  // 004CCCF9 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004CCCFF add esp, 0x04
    if (c.eax != 0) {  // 004CCD04 jz 0x004CCD18
        W32(c.eax, 0x7F5BA0u);  // 004CCD06 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4B4C50u);  // 004CCD0C mov dword ptr [eax+0x04], 0x4B4C50
        W32(c.eax + 0x8u, c.edi);  // 004CCD13 mov [eax+0x08], edi
        goto loc_004CCD1A;  // 004CCD16 jmp 0x004CCD1A
    }
    c.eax = 0u;  // 004CCD18 xor eax, eax
loc_004CCD1A:
    Push(c, 0x0u);  // 004CCD1A push 0x00
    Push(c, c.eax);  // 004CCD1C push eax
    Push(c, c.edi);  // 004CCD1D push edi
    Push(c, 0x0u);  // 004CCD1E push 0x00
    Push(c, 0x0u);  // 004CCD20 push 0x00
    Push(c, 0x0u);  // 004CCD22 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004CCD2A);  // 004CCD24 call [0x0092216C]
    c.ecx = R32(0x921D6Cu);  // 004CCD2A mov ecx, [0x00921D6C]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x848u)));  // 004CCD30 mov al, byte ptr [ecx+0x848]
    c.esp = c.esp + 0x18u;  // 004CCD36 add esp, 0x18
    if ((c.eax & 0xFF) == 0) {  // 004CCD3B jnz 0x004CCD57
        c.eax = 0xE1DF2BE9u;  // 004CCD3D mov eax, 0xE1DF2BE9
        Push(c, c.eax);  // 004CCD42 push eax
        Push(c, c.ecx);  // 004CCD43 push ecx
        c.ecx = R32(c.ecx + 0x4u);  // 004CCD44 mov ecx, [ecx+0x04]
        c.eax = c.esp;  // 004CCD47 mov eax, esp
        W32(c.esp + 0x10u, c.esp);  // 004CCD49 mov [esp+0x10], esp
        W32(c.eax, c.ecx);  // 004CCD4D mov [eax], ecx
        CallAt(c, 0x0011E570, 0x004CCD54);  // 004CCD4F call 0x0011E570
        c.esp = c.esp + 0x8u;  // 004CCD54 add esp, 0x08
    }
    Push(c, 0x83AE34u);  // 004CCD57 push 0x83AE34
    c.ecx = c.esp + 0xCu;  // 004CCD5C lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004CCD65);  // 004CCD60 call 0x0011EB50
    c.edx = c.esp + 0x8u;  // 004CCD65 lea edx, [esp+0x08]
    Push(c, c.edx);  // 004CCD69 push edx
    Push(c, 0x2u);  // 004CCD6A push 0x02
    W32(c.esp + 0x2Cu, 0xAu);  // 004CCD6C mov dword ptr [esp+0x2C], 0x0A
    CallAt(c, R32(0x9222BCu), 0x004CCD7A);  // 004CCD74 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 004CCD7A add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 004CCD7D lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.esi);  // 004CCD81 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x004CCD8A);  // 004CCD85 call 0x0011D640
    Push(c, 0x83AECCu);  // 004CCD8A push 0x83AECC
    c.ecx = c.esp + 0xCu;  // 004CCD8F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004CCD98);  // 004CCD93 call 0x0011EB50
    Push(c, 0xCE57E2F1u);  // 004CCD98 push 0xCE57E2F1
    c.eax = c.esp + 0xCu;  // 004CCD9D lea eax, [esp+0x0C]
    Push(c, c.eax);  // 004CCDA1 push eax
    Push(c, 0x4u);  // 004CCDA2 push 0x04
    W32(c.esp + 0x30u, 0xBu);  // 004CCDA4 mov dword ptr [esp+0x30], 0x0B
    CallAt(c, R32(0x9222B0u), 0x004CCDB2);  // 004CCDAC call [0x009222B0]
    c.esp = c.esp + 0xCu;  // 004CCDB2 add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 004CCDB5 lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.esi);  // 004CCDB9 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x004CCDC2);  // 004CCDBD call 0x0011D640
    Push(c, 0x4u);  // 004CCDC2 push 0x04
    CallAt(c, R32(0x9222D0u), 0x004CCDCA);  // 004CCDC4 call [0x009222D0]
    c.eax = R32(0x921D6Cu);  // 004CCDCA mov eax, [0x00921D6C]
    c.esp = c.esp + 0x4u;  // 004CCDCF add esp, 0x04
    if (c.eax != 0) {  // 004CCDD4 jz 0x004CCDDB
        c.eax = c.eax + 0x4u;  // 004CCDD6 add eax, 0x04
        goto loc_004CCDDD;  // 004CCDD9 jmp 0x004CCDDD
    }
    c.eax = 0u;  // 004CCDDB xor eax, eax
loc_004CCDDD:
    c.edi = R32(c.eax);  // 004CCDDD mov edi, [eax]
    Push(c, 0xCu);  // 004CCDDF push 0x0C
    CallAt(c, R32(0x922928u), 0x004CCDE7);  // 004CCDE1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004CCDE7 add esp, 0x04
    if (c.eax != 0) {  // 004CCDEC jz 0x004CCE00
        W32(c.eax, 0x7F5BA0u);  // 004CCDEE mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4CA040u);  // 004CCDF4 mov dword ptr [eax+0x04], 0x4CA040
        W32(c.eax + 0x8u, c.edi);  // 004CCDFB mov [eax+0x08], edi
        goto loc_004CCE02;  // 004CCDFE jmp 0x004CCE02
    }
    c.eax = 0u;  // 004CCE00 xor eax, eax
loc_004CCE02:
    Push(c, 0x0u);  // 004CCE02 push 0x00
    Push(c, c.eax);  // 004CCE04 push eax
    Push(c, c.edi);  // 004CCE05 push edi
    Push(c, 0x0u);  // 004CCE06 push 0x00
    Push(c, 0x0u);  // 004CCE08 push 0x00
    Push(c, 0x0u);  // 004CCE0A push 0x00
    CallAt(c, R32(0x92216Cu), 0x004CCE12);  // 004CCE0C call [0x0092216C]
    c.eax = R32(0x921D6Cu);  // 004CCE12 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x18u;  // 004CCE17 add esp, 0x18
    if (c.eax != 0) {  // 004CCE1C jz 0x004CCE23
        c.ecx = c.eax + 0x4u;  // 004CCE1E lea ecx, [eax+0x04]
        goto loc_004CCE25;  // 004CCE21 jmp 0x004CCE25
    }
    c.ecx = 0u;  // 004CCE23 xor ecx, ecx
loc_004CCE25:
    c.eax = 0x4CE6BD5Bu;  // 004CCE25 mov eax, 0x4CE6BD5B
    Push(c, c.eax);  // 004CCE2A push eax
    Push(c, c.ecx);  // 004CCE2B push ecx
    c.ecx = R32(c.ecx);  // 004CCE2C mov ecx, [ecx]
    c.eax = c.esp;  // 004CCE2E mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 004CCE30 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 004CCE34 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004CCE3B);  // 004CCE36 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004CCE3B add esp, 0x08
    Push(c, 0x83AE34u);  // 004CCE3E push 0x83AE34
    c.ecx = c.esp + 0xCu;  // 004CCE43 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004CCE4C);  // 004CCE47 call 0x0011EB50
    c.edx = c.esp + 0x8u;  // 004CCE4C lea edx, [esp+0x08]
    Push(c, c.edx);  // 004CCE50 push edx
    Push(c, 0x4u);  // 004CCE51 push 0x04
    W32(c.esp + 0x2Cu, 0xCu);  // 004CCE53 mov dword ptr [esp+0x2C], 0x0C
    CallAt(c, R32(0x9222BCu), 0x004CCE61);  // 004CCE5B call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 004CCE61 add esp, 0x08
    goto loc_004CCF00;  // 004CCE64 jmp 0x004CCF00
loc_004CCE69:
    Push(c, 0x83AE34u);  // 004CCE69 push 0x83AE34
    CallAt(c, 0x0011EB50, 0x004CCE73);  // 004CCE6E call 0x0011EB50
    Push(c, 0xCE57E2F7u);  // 004CCE73 push 0xCE57E2F7
    c.eax = c.esp + 0xCu;  // 004CCE78 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 004CCE7C push eax
    Push(c, 0x2u);  // 004CCE7D push 0x02
    W32(c.esp + 0x30u, 0xDu);  // 004CCE7F mov dword ptr [esp+0x30], 0x0D
    CallAt(c, R32(0x9222B0u), 0x004CCE8D);  // 004CCE87 call [0x009222B0]
    c.esp = c.esp + 0xCu;  // 004CCE8D add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 004CCE90 lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.esi);  // 004CCE94 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x004CCE9D);  // 004CCE98 call 0x0011D640
    Push(c, 0x83AE34u);  // 004CCE9D push 0x83AE34
    c.ecx = c.esp + 0xCu;  // 004CCEA2 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004CCEAB);  // 004CCEA6 call 0x0011EB50
    Push(c, 0xCE57E2F6u);  // 004CCEAB push 0xCE57E2F6
    c.ecx = c.esp + 0xCu;  // 004CCEB0 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 004CCEB4 push ecx
    Push(c, 0x3u);  // 004CCEB5 push 0x03
    W32(c.esp + 0x30u, 0xEu);  // 004CCEB7 mov dword ptr [esp+0x30], 0x0E
    CallAt(c, R32(0x9222B0u), 0x004CCEC5);  // 004CCEBF call [0x009222B0]
    c.esp = c.esp + 0xCu;  // 004CCEC5 add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 004CCEC8 lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.esi);  // 004CCECC mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x004CCED5);  // 004CCED0 call 0x0011D640
    Push(c, 0x83AE34u);  // 004CCED5 push 0x83AE34
    c.ecx = c.esp + 0xCu;  // 004CCEDA lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004CCEE3);  // 004CCEDE call 0x0011EB50
    Push(c, 0xCE57E2F1u);  // 004CCEE3 push 0xCE57E2F1
    c.edx = c.esp + 0xCu;  // 004CCEE8 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 004CCEEC push edx
    Push(c, 0x4u);  // 004CCEED push 0x04
    W32(c.esp + 0x30u, 0xFu);  // 004CCEEF mov dword ptr [esp+0x30], 0x0F
    CallAt(c, R32(0x9222B0u), 0x004CCEFD);  // 004CCEF7 call [0x009222B0]
    c.esp = c.esp + 0xCu;  // 004CCEFD add esp, 0x0C
loc_004CCF00:
    c.ecx = c.esp + 0x8u;  // 004CCF00 lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.esi);  // 004CCF04 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x004CCF0D);  // 004CCF08 call 0x0011D640
    c.eax = R32(0x921D6Cu);  // 004CCF0D mov eax, [0x00921D6C]
    c.eax = R32(c.eax + 0x8E8u);  // 004CCF12 mov eax, [eax+0x8E8]
    c.ecx = 0u;  // 004CCF18 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x4u)) ? 1u : 0u);  // 004CCF1D setl cl
    c.eax = c.ecx;  // 004CCF20 mov eax, ecx
    ua = c.eax;
    c.ecx = c.esp + 0x8u;  // 004CCF24 lea ecx, [esp+0x08]
    if (ua == 0) goto loc_004CD286;  // 004CCF28 jz 0x004CD286
    Push(c, 0x83AECCu);  // 004CCF2E push 0x83AECC
    CallAt(c, 0x0011EB50, 0x004CCF38);  // 004CCF33 call 0x0011EB50
    c.edx = c.esp + 0x8u;  // 004CCF38 lea edx, [esp+0x08]
    Push(c, c.edx);  // 004CCF3C push edx
    Push(c, 0x2u);  // 004CCF3D push 0x02
    W32(c.esp + 0x2Cu, 0x10u);  // 004CCF3F mov dword ptr [esp+0x2C], 0x10
    CallAt(c, R32(0x9222BCu), 0x004CCF4D);  // 004CCF47 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 004CCF4D add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 004CCF50 lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.esi);  // 004CCF54 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x004CCF5D);  // 004CCF58 call 0x0011D640
    Push(c, 0x2u);  // 004CCF5D push 0x02
    CallAt(c, R32(0x9222D0u), 0x004CCF65);  // 004CCF5F call [0x009222D0]
    c.eax = R32(0x921D6Cu);  // 004CCF65 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x4u;  // 004CCF6A add esp, 0x04
    if (c.eax != 0) {  // 004CCF6F jz 0x004CCF76
        c.eax = c.eax + 0x4u;  // 004CCF71 add eax, 0x04
        goto loc_004CCF78;  // 004CCF74 jmp 0x004CCF78
    }
    c.eax = 0u;  // 004CCF76 xor eax, eax
loc_004CCF78:
    c.edi = R32(c.eax);  // 004CCF78 mov edi, [eax]
    Push(c, 0xCu);  // 004CCF7A push 0x0C
    CallAt(c, R32(0x922928u), 0x004CCF82);  // 004CCF7C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004CCF82 add esp, 0x04
    if (c.eax != 0) {  // 004CCF87 jz 0x004CCF9B
        W32(c.eax, 0x7F5BA0u);  // 004CCF89 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4B4CC0u);  // 004CCF8F mov dword ptr [eax+0x04], 0x4B4CC0
        W32(c.eax + 0x8u, c.edi);  // 004CCF96 mov [eax+0x08], edi
        goto loc_004CCF9D;  // 004CCF99 jmp 0x004CCF9D
    }
    c.eax = 0u;  // 004CCF9B xor eax, eax
loc_004CCF9D:
    Push(c, 0x0u);  // 004CCF9D push 0x00
    Push(c, c.eax);  // 004CCF9F push eax
    Push(c, c.edi);  // 004CCFA0 push edi
    Push(c, 0x0u);  // 004CCFA1 push 0x00
    Push(c, 0x0u);  // 004CCFA3 push 0x00
    Push(c, 0x0u);  // 004CCFA5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004CCFAD);  // 004CCFA7 call [0x0092216C]
    c.eax = R32(0x921D6Cu);  // 004CCFAD mov eax, [0x00921D6C]
    c.esp = c.esp + 0x18u;  // 004CCFB2 add esp, 0x18
    if (c.eax != 0) {  // 004CCFB7 jz 0x004CCFBE
        c.ecx = c.eax + 0x4u;  // 004CCFB9 lea ecx, [eax+0x04]
        goto loc_004CCFC0;  // 004CCFBC jmp 0x004CCFC0
    }
    c.ecx = 0u;  // 004CCFBE xor ecx, ecx
loc_004CCFC0:
    c.eax = 0xB2CD278Eu;  // 004CCFC0 mov eax, 0xB2CD278E
    Push(c, c.eax);  // 004CCFC5 push eax
    Push(c, c.ecx);  // 004CCFC6 push ecx
    c.ecx = R32(c.ecx);  // 004CCFC7 mov ecx, [ecx]
    c.eax = c.esp;  // 004CCFC9 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 004CCFCB mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 004CCFCF mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004CCFD6);  // 004CCFD1 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004CCFD6 add esp, 0x08
    Push(c, 0x83AE34u);  // 004CCFD9 push 0x83AE34
    c.ecx = c.esp + 0xCu;  // 004CCFDE lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004CCFE7);  // 004CCFE2 call 0x0011EB50
    c.edx = c.esp + 0x8u;  // 004CCFE7 lea edx, [esp+0x08]
    Push(c, c.edx);  // 004CCFEB push edx
    Push(c, 0x2u);  // 004CCFEC push 0x02
    W32(c.esp + 0x2Cu, 0x11u);  // 004CCFEE mov dword ptr [esp+0x2C], 0x11
    CallAt(c, R32(0x9222BCu), 0x004CCFFC);  // 004CCFF6 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 004CCFFC add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 004CCFFF lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.esi);  // 004CD003 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x004CD00C);  // 004CD007 call 0x0011D640
    Push(c, 0x83AECCu);  // 004CD00C push 0x83AECC
    c.ecx = c.esp + 0xCu;  // 004CD011 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004CD01A);  // 004CD015 call 0x0011EB50
    Push(c, 0xCE57E2FDu);  // 004CD01A push 0xCE57E2FD
    c.eax = c.esp + 0xCu;  // 004CD01F lea eax, [esp+0x0C]
    Push(c, c.eax);  // 004CD023 push eax
    Push(c, 0x8u);  // 004CD024 push 0x08
    W32(c.esp + 0x30u, 0x12u);  // 004CD026 mov dword ptr [esp+0x30], 0x12
    CallAt(c, R32(0x9222B0u), 0x004CD034);  // 004CD02E call [0x009222B0]
    c.esp = c.esp + 0xCu;  // 004CD034 add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 004CD037 lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.esi);  // 004CD03B mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x004CD044);  // 004CD03F call 0x0011D640
    LoadSS(c, 0, R32(0x7FEB30u));  // 004CD044 movss xmm0, dword ptr [0x007FEB30]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 004CD04C movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(0x7FEB2Cu));  // 004CD052 movss xmm0, dword ptr [0x007FEB2C]
    c.ecx = c.esp + 0x10u;  // 004CD05A lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004CD05E push ecx
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 004CD05F movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x83EB98u));  // 004CD065 movss xmm0, dword ptr [0x0083EB98]
    Push(c, 0x8u);  // 004CD06D push 0x08
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 004CD06F movss [esp+0x20], xmm0
    CallAt(c, R32(0x9222CCu), 0x004CD07B);  // 004CD075 call [0x009222CC]
    Push(c, 0x8u);  // 004CD07B push 0x08
    CallAt(c, R32(0x9222D0u), 0x004CD083);  // 004CD07D call [0x009222D0]
    c.eax = R32(0x921D6Cu);  // 004CD083 mov eax, [0x00921D6C]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x94Cu)));  // 004CD088 mov cl, byte ptr [eax+0x94C]
    c.esp = c.esp + 0xCu;  // 004CD08E add esp, 0x0C
    if ((c.ecx & 0xFF) == 0) {  // 004CD093 jnz 0x004CD0AF
        c.edx = R32(c.eax + 0x4u);  // 004CD095 mov edx, [eax+0x04]
        c.ecx = 0x4BEAC305u;  // 004CD098 mov ecx, 0x4BEAC305
        Push(c, c.ecx);  // 004CD09D push ecx
        Push(c, c.ecx);  // 004CD09E push ecx
        c.ecx = c.esp;  // 004CD09F mov ecx, esp
        W32(c.esp + 0x10u, c.esp);  // 004CD0A1 mov [esp+0x10], esp
        W32(c.ecx, c.edx);  // 004CD0A5 mov [ecx], edx
        CallAt(c, 0x0011E570, 0x004CD0AC);  // 004CD0A7 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 004CD0AC add esp, 0x08
    }
    Push(c, 0x83AE34u);  // 004CD0AF push 0x83AE34
    c.ecx = c.esp + 0xCu;  // 004CD0B4 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004CD0BD);  // 004CD0B8 call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 004CD0BD lea eax, [esp+0x08]
    Push(c, c.eax);  // 004CD0C1 push eax
    Push(c, 0x8u);  // 004CD0C2 push 0x08
    W32(c.esp + 0x2Cu, 0x13u);  // 004CD0C4 mov dword ptr [esp+0x2C], 0x13
    CallAt(c, R32(0x9222BCu), 0x004CD0D2);  // 004CD0CC call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 004CD0D2 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 004CD0D5 lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.esi);  // 004CD0D9 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x004CD0E2);  // 004CD0DD call 0x0011D640
    Push(c, 0x83AECCu);  // 004CD0E2 push 0x83AECC
    c.ecx = c.esp + 0xCu;  // 004CD0E7 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004CD0F0);  // 004CD0EB call 0x0011EB50
    Push(c, 0xCE57E2FCu);  // 004CD0F0 push 0xCE57E2FC
    c.ecx = c.esp + 0xCu;  // 004CD0F5 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 004CD0F9 push ecx
    Push(c, 0x9u);  // 004CD0FA push 0x09
    W32(c.esp + 0x30u, 0x14u);  // 004CD0FC mov dword ptr [esp+0x30], 0x14
    CallAt(c, R32(0x9222B0u), 0x004CD10A);  // 004CD104 call [0x009222B0]
    c.esp = c.esp + 0xCu;  // 004CD10A add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 004CD10D lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.esi);  // 004CD111 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x004CD11A);  // 004CD115 call 0x0011D640
    LoadSS(c, 0, R32(0x7FEB28u));  // 004CD11A movss xmm0, dword ptr [0x007FEB28]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 004CD122 movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(0x7FEB24u));  // 004CD128 movss xmm0, dword ptr [0x007FEB24]
    c.edx = c.esp + 0x10u;  // 004CD130 lea edx, [esp+0x10]
    Push(c, c.edx);  // 004CD134 push edx
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 004CD135 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x83EB98u));  // 004CD13B movss xmm0, dword ptr [0x0083EB98]
    Push(c, 0x9u);  // 004CD143 push 0x09
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 004CD145 movss [esp+0x20], xmm0
    CallAt(c, R32(0x9222CCu), 0x004CD151);  // 004CD14B call [0x009222CC]
    Push(c, 0x9u);  // 004CD151 push 0x09
    CallAt(c, R32(0x9222D0u), 0x004CD159);  // 004CD153 call [0x009222D0]
    c.eax = R32(0x921D6Cu);  // 004CD159 mov eax, [0x00921D6C]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x849u)));  // 004CD15E mov cl, byte ptr [eax+0x849]
    c.esp = c.esp + 0xCu;  // 004CD164 add esp, 0x0C
    if ((c.ecx & 0xFF) == 0) {  // 004CD169 jnz 0x004CD185
        c.eax = R32(c.eax + 0x4u);  // 004CD16B mov eax, [eax+0x04]
        c.ecx = 0x4BEAE305u;  // 004CD16E mov ecx, 0x4BEAE305
        Push(c, c.ecx);  // 004CD173 push ecx
        Push(c, c.ecx);  // 004CD174 push ecx
        c.ecx = c.esp;  // 004CD175 mov ecx, esp
        W32(c.esp + 0x10u, c.esp);  // 004CD177 mov [esp+0x10], esp
        W32(c.ecx, c.eax);  // 004CD17B mov [ecx], eax
        CallAt(c, 0x0011E570, 0x004CD182);  // 004CD17D call 0x0011E570
        c.esp = c.esp + 0x8u;  // 004CD182 add esp, 0x08
    }
    Push(c, 0x83AE34u);  // 004CD185 push 0x83AE34
    c.ecx = c.esp + 0xCu;  // 004CD18A lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004CD193);  // 004CD18E call 0x0011EB50
    c.ecx = c.esp + 0x8u;  // 004CD193 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 004CD197 push ecx
    Push(c, 0x9u);  // 004CD198 push 0x09
    W32(c.esp + 0x2Cu, 0x15u);  // 004CD19A mov dword ptr [esp+0x2C], 0x15
    CallAt(c, R32(0x9222BCu), 0x004CD1A8);  // 004CD1A2 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 004CD1A8 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 004CD1AB lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.esi);  // 004CD1AF mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x004CD1B8);  // 004CD1B3 call 0x0011D640
    Push(c, 0x83AECCu);  // 004CD1B8 push 0x83AECC
    c.ecx = c.esp + 0xCu;  // 004CD1BD lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004CD1C6);  // 004CD1C1 call 0x0011EB50
    Push(c, 0xCAFC5EA9u);  // 004CD1C6 push 0xCAFC5EA9
    c.edx = c.esp + 0xCu;  // 004CD1CB lea edx, [esp+0x0C]
    Push(c, c.edx);  // 004CD1CF push edx
    Push(c, 0xAu);  // 004CD1D0 push 0x0A
    W32(c.esp + 0x30u, 0x16u);  // 004CD1D2 mov dword ptr [esp+0x30], 0x16
    CallAt(c, R32(0x9222B0u), 0x004CD1E0);  // 004CD1DA call [0x009222B0]
    c.esp = c.esp + 0xCu;  // 004CD1E0 add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 004CD1E3 lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.esi);  // 004CD1E7 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x004CD1F0);  // 004CD1EB call 0x0011D640
    LoadSS(c, 0, R32(0x7FEB20u));  // 004CD1F0 movss xmm0, dword ptr [0x007FEB20]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 004CD1F8 movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(0x7FEB1Cu));  // 004CD1FE movss xmm0, dword ptr [0x007FEB1C]
    c.eax = c.esp + 0x10u;  // 004CD206 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004CD20A push eax
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 004CD20B movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x83EB98u));  // 004CD211 movss xmm0, dword ptr [0x0083EB98]
    Push(c, 0xAu);  // 004CD219 push 0x0A
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 004CD21B movss [esp+0x20], xmm0
    CallAt(c, R32(0x9222CCu), 0x004CD227);  // 004CD221 call [0x009222CC]
    Push(c, 0xAu);  // 004CD227 push 0x0A
    CallAt(c, R32(0x9222D0u), 0x004CD22F);  // 004CD229 call [0x009222D0]
    c.eax = R32(0x921D6Cu);  // 004CD22F mov eax, [0x00921D6C]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x84Au)));  // 004CD234 mov cl, byte ptr [eax+0x84A]
    c.esp = c.esp + 0xCu;  // 004CD23A add esp, 0x0C
    if ((c.ecx & 0xFF) == 0) {  // 004CD23F jnz 0x004CD25B
        c.edx = R32(c.eax + 0x4u);  // 004CD241 mov edx, [eax+0x04]
        c.ecx = 0xC6B57A8Cu;  // 004CD244 mov ecx, 0xC6B57A8C
        Push(c, c.ecx);  // 004CD249 push ecx
        Push(c, c.ecx);  // 004CD24A push ecx
        c.ecx = c.esp;  // 004CD24B mov ecx, esp
        W32(c.esp + 0x10u, c.esp);  // 004CD24D mov [esp+0x10], esp
        W32(c.ecx, c.edx);  // 004CD251 mov [ecx], edx
        CallAt(c, 0x0011E570, 0x004CD258);  // 004CD253 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 004CD258 add esp, 0x08
    }
    Push(c, 0x83AE34u);  // 004CD25B push 0x83AE34
    c.ecx = c.esp + 0xCu;  // 004CD260 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004CD269);  // 004CD264 call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 004CD269 lea eax, [esp+0x08]
    Push(c, c.eax);  // 004CD26D push eax
    Push(c, 0xAu);  // 004CD26E push 0x0A
    W32(c.esp + 0x2Cu, 0x17u);  // 004CD270 mov dword ptr [esp+0x2C], 0x17
    CallAt(c, R32(0x9222BCu), 0x004CD27E);  // 004CD278 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 004CD27E add esp, 0x08
    goto loc_004CD31D;  // 004CD281 jmp 0x004CD31D
loc_004CD286:
    Push(c, 0x83AE34u);  // 004CD286 push 0x83AE34
    CallAt(c, 0x0011EB50, 0x004CD290);  // 004CD28B call 0x0011EB50
    Push(c, 0xCE57E2FDu);  // 004CD290 push 0xCE57E2FD
    c.ecx = c.esp + 0xCu;  // 004CD295 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 004CD299 push ecx
    Push(c, 0x8u);  // 004CD29A push 0x08
    W32(c.esp + 0x30u, 0x18u);  // 004CD29C mov dword ptr [esp+0x30], 0x18
    CallAt(c, R32(0x9222B0u), 0x004CD2AA);  // 004CD2A4 call [0x009222B0]
    c.esp = c.esp + 0xCu;  // 004CD2AA add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 004CD2AD lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.esi);  // 004CD2B1 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x004CD2BA);  // 004CD2B5 call 0x0011D640
    Push(c, 0x83AE34u);  // 004CD2BA push 0x83AE34
    c.ecx = c.esp + 0xCu;  // 004CD2BF lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004CD2C8);  // 004CD2C3 call 0x0011EB50
    Push(c, 0xCE57E2FCu);  // 004CD2C8 push 0xCE57E2FC
    c.edx = c.esp + 0xCu;  // 004CD2CD lea edx, [esp+0x0C]
    Push(c, c.edx);  // 004CD2D1 push edx
    Push(c, 0x9u);  // 004CD2D2 push 0x09
    W32(c.esp + 0x30u, 0x19u);  // 004CD2D4 mov dword ptr [esp+0x30], 0x19
    CallAt(c, R32(0x9222B0u), 0x004CD2E2);  // 004CD2DC call [0x009222B0]
    c.esp = c.esp + 0xCu;  // 004CD2E2 add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 004CD2E5 lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.esi);  // 004CD2E9 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x004CD2F2);  // 004CD2ED call 0x0011D640
    Push(c, 0x83AE34u);  // 004CD2F2 push 0x83AE34
    c.ecx = c.esp + 0xCu;  // 004CD2F7 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004CD300);  // 004CD2FB call 0x0011EB50
    Push(c, 0xCAFC5EA9u);  // 004CD300 push 0xCAFC5EA9
    c.eax = c.esp + 0xCu;  // 004CD305 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 004CD309 push eax
    Push(c, 0xAu);  // 004CD30A push 0x0A
    W32(c.esp + 0x30u, 0x1Au);  // 004CD30C mov dword ptr [esp+0x30], 0x1A
    CallAt(c, R32(0x9222B0u), 0x004CD31A);  // 004CD314 call [0x009222B0]
    c.esp = c.esp + 0xCu;  // 004CD31A add esp, 0x0C
loc_004CD31D:
    c.ecx = c.esp + 0x8u;  // 004CD31D lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.esi);  // 004CD321 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x004CD32A);  // 004CD325 call 0x0011D640
    c.ecx = R32(0x921D6Cu);  // 004CD32A mov ecx, [0x00921D6C]
    c.eax = R32(c.ecx + 0x8E8u);  // 004CD330 mov eax, [ecx+0x8E8]
    c.edx = 0u;  // 004CD336 xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(0x6u)) ? 1u : 0u);  // 004CD33B setl dl
    c.ecx = c.esp + 0x8u;  // 004CD33E lea ecx, [esp+0x08]
    c.eax = c.edx;  // 004CD342 mov eax, edx
    if (c.eax == 0) goto loc_004CD4E9;  // 004CD346 jz 0x004CD4E9
    Push(c, 0x83AECCu);  // 004CD34C push 0x83AECC
    CallAt(c, 0x0011EB50, 0x004CD356);  // 004CD351 call 0x0011EB50
    Push(c, 0xCAFC5EA8u);  // 004CD356 push 0xCAFC5EA8
    c.eax = c.esp + 0xCu;  // 004CD35B lea eax, [esp+0x0C]
    Push(c, c.eax);  // 004CD35F push eax
    Push(c, 0xBu);  // 004CD360 push 0x0B
    W32(c.esp + 0x30u, 0x1Bu);  // 004CD362 mov dword ptr [esp+0x30], 0x1B
    CallAt(c, R32(0x9222B0u), 0x004CD370);  // 004CD36A call [0x009222B0]
    c.esp = c.esp + 0xCu;  // 004CD370 add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 004CD373 lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.esi);  // 004CD377 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x004CD380);  // 004CD37B call 0x0011D640
    Push(c, 0xBu);  // 004CD380 push 0x0B
    CallAt(c, R32(0x9222D0u), 0x004CD388);  // 004CD382 call [0x009222D0]
    LoadSS(c, 0, R32(0x7FEB18u));  // 004CD388 movss xmm0, dword ptr [0x007FEB18]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 004CD390 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x7FEB14u));  // 004CD396 movss xmm0, dword ptr [0x007FEB14]
    c.ecx = c.esp + 0x14u;  // 004CD39E lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004CD3A2 push ecx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 004CD3A3 movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x83EC64u));  // 004CD3A9 movss xmm0, dword ptr [0x0083EC64]
    Push(c, 0xBu);  // 004CD3B1 push 0x0B
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004CD3B3 movss [esp+0x24], xmm0
    CallAt(c, R32(0x9222CCu), 0x004CD3BF);  // 004CD3B9 call [0x009222CC]
    c.eax = R32(0x921D6Cu);  // 004CD3BF mov eax, [0x00921D6C]
    c.esp = c.esp + 0xCu;  // 004CD3C4 add esp, 0x0C
    if (c.eax != 0) {  // 004CD3C9 jz 0x004CD3D0
        c.ecx = c.eax + 0x4u;  // 004CD3CB lea ecx, [eax+0x04]
        goto loc_004CD3D2;  // 004CD3CE jmp 0x004CD3D2
    }
    c.ecx = 0u;  // 004CD3D0 xor ecx, ecx
loc_004CD3D2:
    c.edx = R32(c.ecx);  // 004CD3D2 mov edx, [ecx]
    c.eax = 0xC6B55A8Cu;  // 004CD3D4 mov eax, 0xC6B55A8C
    Push(c, c.eax);  // 004CD3D9 push eax
    Push(c, c.ecx);  // 004CD3DA push ecx
    c.eax = c.esp;  // 004CD3DB mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 004CD3DD mov [esp+0x10], esp
    W32(c.eax, c.edx);  // 004CD3E1 mov [eax], edx
    CallAt(c, 0x0011E570, 0x004CD3E8);  // 004CD3E3 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004CD3E8 add esp, 0x08
    Push(c, 0x83AE34u);  // 004CD3EB push 0x83AE34
    c.ecx = c.esp + 0xCu;  // 004CD3F0 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004CD3F9);  // 004CD3F4 call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 004CD3F9 lea eax, [esp+0x08]
    Push(c, c.eax);  // 004CD3FD push eax
    Push(c, 0xBu);  // 004CD3FE push 0x0B
    W32(c.esp + 0x2Cu, 0x1Cu);  // 004CD400 mov dword ptr [esp+0x2C], 0x1C
    CallAt(c, R32(0x9222BCu), 0x004CD40E);  // 004CD408 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 004CD40E add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 004CD411 lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.esi);  // 004CD415 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x004CD41E);  // 004CD419 call 0x0011D640
    Push(c, 0x83AECCu);  // 004CD41E push 0x83AECC
    c.ecx = c.esp + 0xCu;  // 004CD423 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004CD42C);  // 004CD427 call 0x0011EB50
    Push(c, 0xCAFC5EABu);  // 004CD42C push 0xCAFC5EAB
    c.ecx = c.esp + 0xCu;  // 004CD431 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 004CD435 push ecx
    Push(c, 0xCu);  // 004CD436 push 0x0C
    W32(c.esp + 0x30u, 0x1Du);  // 004CD438 mov dword ptr [esp+0x30], 0x1D
    CallAt(c, R32(0x9222B0u), 0x004CD446);  // 004CD440 call [0x009222B0]
    c.esp = c.esp + 0xCu;  // 004CD446 add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 004CD449 lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.esi);  // 004CD44D mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x004CD456);  // 004CD451 call 0x0011D640
    LoadSS(c, 0, R32(0x7FEB10u));  // 004CD456 movss xmm0, dword ptr [0x007FEB10]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 004CD45E movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(0x7FEB0Cu));  // 004CD464 movss xmm0, dword ptr [0x007FEB0C]
    c.edx = c.esp + 0x10u;  // 004CD46C lea edx, [esp+0x10]
    Push(c, c.edx);  // 004CD470 push edx
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 004CD471 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x83EB98u));  // 004CD477 movss xmm0, dword ptr [0x0083EB98]
    Push(c, 0xCu);  // 004CD47F push 0x0C
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 004CD481 movss [esp+0x20], xmm0
    CallAt(c, R32(0x9222CCu), 0x004CD48D);  // 004CD487 call [0x009222CC]
    Push(c, 0xCu);  // 004CD48D push 0x0C
    CallAt(c, R32(0x9222D0u), 0x004CD495);  // 004CD48F call [0x009222D0]
    c.eax = R32(0x921D6Cu);  // 004CD495 mov eax, [0x00921D6C]
    c.esp = c.esp + 0xCu;  // 004CD49A add esp, 0x0C
    if (c.eax != 0) {  // 004CD49F jz 0x004CD4A6
        c.ecx = c.eax + 0x4u;  // 004CD4A1 lea ecx, [eax+0x04]
        goto loc_004CD4A8;  // 004CD4A4 jmp 0x004CD4A8
    }
    c.ecx = 0u;  // 004CD4A6 xor ecx, ecx
loc_004CD4A8:
    c.eax = 0xC6B53A8Cu;  // 004CD4A8 mov eax, 0xC6B53A8C
    Push(c, c.eax);  // 004CD4AD push eax
    Push(c, c.ecx);  // 004CD4AE push ecx
    c.ecx = R32(c.ecx);  // 004CD4AF mov ecx, [ecx]
    c.eax = c.esp;  // 004CD4B1 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 004CD4B3 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 004CD4B7 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004CD4BE);  // 004CD4B9 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004CD4BE add esp, 0x08
    Push(c, 0x83AE34u);  // 004CD4C1 push 0x83AE34
    c.ecx = c.esp + 0xCu;  // 004CD4C6 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004CD4CF);  // 004CD4CA call 0x0011EB50
    c.edx = c.esp + 0x8u;  // 004CD4CF lea edx, [esp+0x08]
    Push(c, c.edx);  // 004CD4D3 push edx
    Push(c, 0xCu);  // 004CD4D4 push 0x0C
    W32(c.esp + 0x2Cu, 0x1Eu);  // 004CD4D6 mov dword ptr [esp+0x2C], 0x1E
    CallAt(c, R32(0x9222BCu), 0x004CD4E4);  // 004CD4DE call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 004CD4E4 add esp, 0x08
    goto loc_004CD548;  // 004CD4E7 jmp 0x004CD548
loc_004CD4E9:
    Push(c, 0x83AE34u);  // 004CD4E9 push 0x83AE34
    CallAt(c, 0x0011EB50, 0x004CD4F3);  // 004CD4EE call 0x0011EB50
    Push(c, 0xCAFC5EA8u);  // 004CD4F3 push 0xCAFC5EA8
    c.eax = c.esp + 0xCu;  // 004CD4F8 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 004CD4FC push eax
    Push(c, 0xBu);  // 004CD4FD push 0x0B
    W32(c.esp + 0x30u, 0x1Fu);  // 004CD4FF mov dword ptr [esp+0x30], 0x1F
    CallAt(c, R32(0x9222B0u), 0x004CD50D);  // 004CD507 call [0x009222B0]
    c.esp = c.esp + 0xCu;  // 004CD50D add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 004CD510 lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.esi);  // 004CD514 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x004CD51D);  // 004CD518 call 0x0011D640
    Push(c, 0x83AE34u);  // 004CD51D push 0x83AE34
    c.ecx = c.esp + 0xCu;  // 004CD522 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004CD52B);  // 004CD526 call 0x0011EB50
    Push(c, 0xCAFC5EABu);  // 004CD52B push 0xCAFC5EAB
    c.ecx = c.esp + 0xCu;  // 004CD530 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 004CD534 push ecx
    Push(c, 0xCu);  // 004CD535 push 0x0C
    W32(c.esp + 0x30u, 0x20u);  // 004CD537 mov dword ptr [esp+0x30], 0x20
    CallAt(c, R32(0x9222B0u), 0x004CD545);  // 004CD53F call [0x009222B0]
    c.esp = c.esp + 0xCu;  // 004CD545 add esp, 0x0C
loc_004CD548:
    c.ecx = c.esp + 0x8u;  // 004CD548 lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.esi);  // 004CD54C mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x004CD555);  // 004CD550 call 0x0011D640
    c.edx = R32(0x921D6Cu);  // 004CD555 mov edx, [0x00921D6C]
    c.eax = R32(c.edx + 0x8E8u);  // 004CD55B mov eax, [edx+0x8E8]
    c.ecx = 0u;  // 004CD561 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x7u)) ? 1u : 0u);  // 004CD566 setl cl
    c.eax = c.ecx;  // 004CD569 mov eax, ecx
    if (c.eax == 0) goto loc_004CD75D;  // 004CD56D jz 0x004CD75D
    Push(c, 0x83AECCu);  // 004CD573 push 0x83AECC
    c.ecx = c.esp + 0xCu;  // 004CD578 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004CD581);  // 004CD57C call 0x0011EB50
    c.edx = c.esp + 0x8u;  // 004CD581 lea edx, [esp+0x08]
    Push(c, c.edx);  // 004CD585 push edx
    Push(c, 0xBu);  // 004CD586 push 0x0B
    W32(c.esp + 0x2Cu, 0x21u);  // 004CD588 mov dword ptr [esp+0x2C], 0x21
    CallAt(c, R32(0x9222BCu), 0x004CD596);  // 004CD590 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 004CD596 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 004CD599 lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.esi);  // 004CD59D mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x004CD5A6);  // 004CD5A1 call 0x0011D640
    Push(c, 0xBu);  // 004CD5A6 push 0x0B
    CallAt(c, R32(0x9222D0u), 0x004CD5AE);  // 004CD5A8 call [0x009222D0]
    LoadSS(c, 0, R32(0x7FEB08u));  // 004CD5AE movss xmm0, dword ptr [0x007FEB08]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 004CD5B6 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x7FEB04u));  // 004CD5BC movss xmm0, dword ptr [0x007FEB04]
    c.eax = c.esp + 0x14u;  // 004CD5C4 lea eax, [esp+0x14]
    Push(c, c.eax);  // 004CD5C8 push eax
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 004CD5C9 movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x7FEB00u));  // 004CD5CF movss xmm0, dword ptr [0x007FEB00]
    Push(c, 0xBu);  // 004CD5D7 push 0x0B
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004CD5D9 movss [esp+0x24], xmm0
    CallAt(c, R32(0x9222CCu), 0x004CD5E5);  // 004CD5DF call [0x009222CC]
    c.eax = R32(0x921D6Cu);  // 004CD5E5 mov eax, [0x00921D6C]
    c.esp = c.esp + 0xCu;  // 004CD5EA add esp, 0x0C
    if (c.eax != 0) {  // 004CD5EF jz 0x004CD5F6
        c.ecx = c.eax + 0x4u;  // 004CD5F1 lea ecx, [eax+0x04]
        goto loc_004CD5F8;  // 004CD5F4 jmp 0x004CD5F8
    }
    c.ecx = 0u;  // 004CD5F6 xor ecx, ecx
loc_004CD5F8:
    c.eax = 0x13923CC7u;  // 004CD5F8 mov eax, 0x13923CC7
    Push(c, c.eax);  // 004CD5FD push eax
    Push(c, c.ecx);  // 004CD5FE push ecx
    c.ecx = R32(c.ecx);  // 004CD5FF mov ecx, [ecx]
    c.eax = c.esp;  // 004CD601 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 004CD603 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 004CD607 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004CD60E);  // 004CD609 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004CD60E add esp, 0x08
    Push(c, 0x83AE34u);  // 004CD611 push 0x83AE34
    c.ecx = c.esp + 0xCu;  // 004CD616 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004CD61F);  // 004CD61A call 0x0011EB50
    c.edx = c.esp + 0x8u;  // 004CD61F lea edx, [esp+0x08]
    Push(c, c.edx);  // 004CD623 push edx
    Push(c, 0xBu);  // 004CD624 push 0x0B
    W32(c.esp + 0x2Cu, 0x22u);  // 004CD626 mov dword ptr [esp+0x2C], 0x22
    CallAt(c, R32(0x9222BCu), 0x004CD634);  // 004CD62E call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 004CD634 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 004CD637 lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.esi);  // 004CD63B mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x004CD644);  // 004CD63F call 0x0011D640
    Push(c, 0x83AECCu);  // 004CD644 push 0x83AECC
    c.ecx = c.esp + 0xCu;  // 004CD649 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004CD652);  // 004CD64D call 0x0011EB50
    Push(c, 0xCAFC5EAAu);  // 004CD652 push 0xCAFC5EAA
    c.eax = c.esp + 0xCu;  // 004CD657 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 004CD65B push eax
    Push(c, 0xDu);  // 004CD65C push 0x0D
    W32(c.esp + 0x30u, 0x23u);  // 004CD65E mov dword ptr [esp+0x30], 0x23
    CallAt(c, R32(0x9222B0u), 0x004CD66C);  // 004CD666 call [0x009222B0]
    c.esp = c.esp + 0xCu;  // 004CD66C add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 004CD66F lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.esi);  // 004CD673 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x004CD67C);  // 004CD677 call 0x0011D640
    Push(c, 0xDu);  // 004CD67C push 0x0D
    CallAt(c, R32(0x9222D0u), 0x004CD684);  // 004CD67E call [0x009222D0]
    c.eax = R32(0x921D6Cu);  // 004CD684 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x4u;  // 004CD689 add esp, 0x04
    if (c.eax != 0) {  // 004CD68E jz 0x004CD695
        c.eax = c.eax + 0x4u;  // 004CD690 add eax, 0x04
        goto loc_004CD697;  // 004CD693 jmp 0x004CD697
    }
    c.eax = 0u;  // 004CD695 xor eax, eax
loc_004CD697:
    c.edi = R32(c.eax);  // 004CD697 mov edi, [eax]
    Push(c, 0xCu);  // 004CD699 push 0x0C
    CallAt(c, R32(0x922928u), 0x004CD6A1);  // 004CD69B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004CD6A1 add esp, 0x04
    if (c.eax != 0) {  // 004CD6A6 jz 0x004CD6BA
        W32(c.eax, 0x7F5BA0u);  // 004CD6A8 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4C8230u);  // 004CD6AE mov dword ptr [eax+0x04], 0x4C8230
        W32(c.eax + 0x8u, c.edi);  // 004CD6B5 mov [eax+0x08], edi
        goto loc_004CD6BC;  // 004CD6B8 jmp 0x004CD6BC
    }
    c.eax = 0u;  // 004CD6BA xor eax, eax
loc_004CD6BC:
    Push(c, 0x0u);  // 004CD6BC push 0x00
    Push(c, c.eax);  // 004CD6BE push eax
    Push(c, c.edi);  // 004CD6BF push edi
    Push(c, 0x0u);  // 004CD6C0 push 0x00
    Push(c, 0x0u);  // 004CD6C2 push 0x00
    Push(c, 0x0u);  // 004CD6C4 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004CD6CC);  // 004CD6C6 call [0x0092216C]
    c.eax = R32(0x921D6Cu);  // 004CD6CC mov eax, [0x00921D6C]
    c.esp = c.esp + 0x18u;  // 004CD6D1 add esp, 0x18
    if (c.eax != 0) {  // 004CD6D6 jz 0x004CD6DD
        c.ecx = c.eax + 0x4u;  // 004CD6D8 lea ecx, [eax+0x04]
        goto loc_004CD6DF;  // 004CD6DB jmp 0x004CD6DF
    }
    c.ecx = 0u;  // 004CD6DD xor ecx, ecx
loc_004CD6DF:
    c.eax = 0x98977C12u;  // 004CD6DF mov eax, 0x98977C12
    Push(c, c.eax);  // 004CD6E4 push eax
    Push(c, c.ecx);  // 004CD6E5 push ecx
    c.ecx = R32(c.ecx);  // 004CD6E6 mov ecx, [ecx]
    c.eax = c.esp;  // 004CD6E8 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 004CD6EA mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 004CD6EE mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004CD6F5);  // 004CD6F0 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004CD6F5 add esp, 0x08
    Push(c, 0x83AE34u);  // 004CD6F8 push 0x83AE34
    c.ecx = c.esp + 0xCu;  // 004CD6FD lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004CD706);  // 004CD701 call 0x0011EB50
    c.edx = c.esp + 0x8u;  // 004CD706 lea edx, [esp+0x08]
    Push(c, c.edx);  // 004CD70A push edx
    Push(c, 0xDu);  // 004CD70B push 0x0D
    W32(c.esp + 0x2Cu, 0x24u);  // 004CD70D mov dword ptr [esp+0x2C], 0x24
    CallAt(c, R32(0x9222BCu), 0x004CD71B);  // 004CD715 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 004CD71B add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 004CD71E lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.esi);  // 004CD722 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x004CD72B);  // 004CD726 call 0x0011D640
    c.eax = R32(0x921D6Cu);  // 004CD72B mov eax, [0x00921D6C]
    if (c.eax != 0) {  // 004CD732 jz 0x004CD739
        c.eax = c.eax + 0x4u;  // 004CD734 add eax, 0x04
        goto loc_004CD73B;  // 004CD737 jmp 0x004CD73B
    }
    c.eax = 0u;  // 004CD739 xor eax, eax
loc_004CD73B:
    c.eax = R32(c.eax);  // 004CD73B mov eax, [eax]
    Push(c, 0xD3923CC4u);  // 004CD73D push 0xD3923CC4
    Push(c, c.eax);  // 004CD742 push eax
    CallAt(c, R32(0x9221A4u), 0x004CD749);  // 004CD743 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 004CD749 add esp, 0x08
    c.ecx = R32(c.esp + 0x1Cu);  // 004CD74C mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 004CD750 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 004CD757 pop edi
    c.esi = Pop(c);  // 004CD758 pop esi
    c.esp = c.esp + 0x20u;  // 004CD759 add esp, 0x20
    return Ret(c);  // 004CD75C ret
loc_004CD75D:
    Push(c, 0x83AE34u);  // 004CD75D push 0x83AE34
    c.ecx = c.esp + 0x10u;  // 004CD762 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004CD76B);  // 004CD766 call 0x0011EB50
    Push(c, 0xCAFC5EAAu);  // 004CD76B push 0xCAFC5EAA
    c.ecx = c.esp + 0x10u;  // 004CD770 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004CD774 push ecx
    Push(c, 0xDu);  // 004CD775 push 0x0D
    W32(c.esp + 0x30u, 0x25u);  // 004CD777 mov dword ptr [esp+0x30], 0x25
    CallAt(c, R32(0x9222B0u), 0x004CD785);  // 004CD77F call [0x009222B0]
    c.esp = c.esp + 0xCu;  // 004CD785 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 004CD788 lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, c.esi);  // 004CD78C mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x004CD795);  // 004CD790 call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 004CD795 mov ecx, [esp+0x1C]
    c.edi = Pop(c);  // 004CD799 pop edi
    W32(c.fs_base, c.ecx);  // 004CD79A mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004CD7A1 pop esi
    c.esp = c.esp + 0x20u;  // 004CD7A2 add esp, 0x20
    return Ret(c);  // 004CD7A5 ret
}

// BroLvl_tunisia_TankPathSwitches_WaitTillLoop_4D530D (004D530D): a piece of BroLvl_tunisia_TankPathSwitches (+0x3D); the texts pathexitswitch, offramp, offramp2, offramp_alternate, offramp_after1, offramp_notleadtank, eventwait, eventwait_after1, pzsshoot, event2_freewait, triggeredthink, spawnphase2, spawnphase3, voice_depot, deathrollon, deathrolloff, pause5, e7p1pause3, e7p2pause3, e7p3pause3; calls Scr_WaitTill, ScrHandle_GetString2B10, ScriptString_Release, ScriptString_Equals, Scr_StartThread_ent_i_ORAN, ScrObj_GetField_FEFDB41B, ScrObj_SetField_FEFDB41B, ScrIface_NotifyName, ScrField_Default_9A652FCD, BroLvl_tunisia_SetGoalDefault70C2E5BB, BroLvl_tunisia_NotifyDefault70C2E5BB, Scr_StartThread_ent_f_PROLOGUE, BroLvl_tunisia_GetTargetNode; the script interface's 0x922980, 0x922888, 0x922928, 0x92216C, 0x92297C, 0x9221A4, 0x922990, 0x922884; a loop
void BroLvl_tunisia_TankPathSwitches_WaitTillLoop_4D530D(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = c.ecx;  // 004D530D lea ecx, [ecx]
loc_004D5310:
    Push(c, 0xED6F4F3Du);  // 004D5310 push 0xED6F4F3D
    Push(c, c.eax);  // 004D5315 push eax
    CallAt(c, R32(0x922980u), 0x004D531C);  // 004D5316 call [0x00922980]
    c.ecx = R32(0x922EC0u);  // 004D531C mov ecx, [0x00922EC0]
    c.esp = c.esp + 0x8u;  // 004D5322 add esp, 0x08
    if (c.eax == c.ecx) goto loc_004D53A6;  // 004D5327 jz 0x004D53A6
    c.eax = R32(c.esp + 0xCu);  // 004D5329 mov eax, [esp+0x0C]
    Push(c, 0xED6F4F3Du);  // 004D532D push 0xED6F4F3D
    Push(c, c.eax);  // 004D5332 push eax
    CallAt(c, R32(0x922980u), 0x004D5339);  // 004D5333 call [0x00922980]
    c.esp = c.esp + 0x8u;  // 004D5339 add esp, 0x08
    if (c.eax != 0x1u) goto loc_004D53A6;  // 004D533F jnz 0x004D53A6
    c.ecx = c.esp + 0xCu;  // 004D5341 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 004D5345 push ecx
    Push(c, c.esi);  // 004D5346 push esi
    CallAt(c, R32(0x922888u), 0x004D534D);  // 004D5347 call [0x00922888]
    c.esp = c.esp + 0x8u;  // 004D534D add esp, 0x08
    c.eax = 0x1EAC1477u;  // 004D5350 mov eax, 0x1EAC1477
    Push(c, c.eax);  // 004D5355 push eax
    Push(c, c.ecx);  // 004D5356 push ecx
    c.eax = c.esp;  // 004D5357 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004D5359 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 004D535D mov [eax], esi
    CallAt(c, 0x0011E570, 0x004D5364);  // 004D535F call 0x0011E570
    Push(c, 0x10u);  // 004D5364 push 0x10
    CallAt(c, R32(0x922928u), 0x004D536C);  // 004D5366 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 004D536C add esp, 0x0C
    if (c.eax != 0) {  // 004D5371 jz 0x004D538C
        W32(c.eax, 0x7F8F1Cu);  // 004D5373 mov dword ptr [eax], 0x7F8F1C
        W32(c.eax + 0x4u, 0x4B74E0u);  // 004D5379 mov dword ptr [eax+0x04], 0x4B74E0
        W32(c.eax + 0x8u, c.esi);  // 004D5380 mov [eax+0x08], esi
        c.edx = R32(c.esp + 0xCu);  // 004D5383 mov edx, [esp+0x0C]
        W32(c.eax + 0xCu, c.edx);  // 004D5387 mov [eax+0x0C], edx
        goto loc_004D538E;  // 004D538A jmp 0x004D538E
    }
    c.eax = 0u;  // 004D538C xor eax, eax
loc_004D538E:
    Push(c, 0x0u);  // 004D538E push 0x00
    Push(c, c.eax);  // 004D5390 push eax
    Push(c, c.esi);  // 004D5391 push esi
    Push(c, 0x0u);  // 004D5392 push 0x00
    Push(c, 0x0u);  // 004D5394 push 0x00
    Push(c, 0x0u);  // 004D5396 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D539E);  // 004D5398 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004D539E add esp, 0x18
    goto loc_004D5F49;  // 004D53A1 jmp 0x004D5F49
loc_004D53A6:
    c.eax = c.esp + 0x74u;  // 004D53A6 lea eax, [esp+0x74]
    Push(c, c.eax);  // 004D53AA push eax
    c.ecx = c.esp + 0x10u;  // 004D53AB lea ecx, [esp+0x10]
    CallAt(c, 0x00119C90, 0x004D53B4);  // 004D53AF call 0x00119C90
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x74u;  // 004D53B7 lea ecx, [esp+0x74]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 004D53BB setnz bl
    CallAt(c, 0x0011D640, 0x004D53C3);  // 004D53BE call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_004D5F49;  // 004D53C5 jz 0x004D5F49
    c.ecx = c.esp + 0x60u;  // 004D53CB lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 004D53CF push ecx
    c.ecx = c.esp + 0x10u;  // 004D53D0 lea ecx, [esp+0x10]
    CallAt(c, 0x00119C90, 0x004D53D9);  // 004D53D4 call 0x00119C90
    Push(c, 0x7FE968u);  // 004D53D9 push 0x7FE968
    Push(c, c.eax);  // 004D53DE push eax
    W32(c.esp + 0xA4u, 0x0u);  // 004D53DF mov dword ptr [esp+0xA4], 0x00
    CallAt(c, 0x0011D7C0, 0x004D53EF);  // 004D53EA call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004D53EF add esp, 0x08
    c.ecx = c.esp + 0x60u;  // 004D53F2 lea ecx, [esp+0x60]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004D53F6 mov bl, al
    W32(c.esp + 0x9Cu, c.edi);  // 004D53F8 mov [esp+0x9C], edi
    CallAt(c, 0x0011D640, 0x004D5404);  // 004D53FF call 0x0011D640
    if ((c.ebx & 0xFF) != 0) goto loc_004D5F8D;  // 004D5406 jnz 0x004D5F8D
    c.edx = c.esp + 0x50u;  // 004D540C lea edx, [esp+0x50]
    Push(c, c.edx);  // 004D5410 push edx
    c.ecx = c.esp + 0x10u;  // 004D5411 lea ecx, [esp+0x10]
    CallAt(c, 0x00119C90, 0x004D541A);  // 004D5415 call 0x00119C90
    Push(c, 0x7FF174u);  // 004D541A push 0x7FF174
    Push(c, c.eax);  // 004D541F push eax
    W32(c.esp + 0xA4u, 0x1u);  // 004D5420 mov dword ptr [esp+0xA4], 0x01
    CallAt(c, 0x0011D7C0, 0x004D5430);  // 004D542B call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004D5430 add esp, 0x08
    c.ecx = c.esp + 0x50u;  // 004D5433 lea ecx, [esp+0x50]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004D5437 mov bl, al
    W32(c.esp + 0x9Cu, c.edi);  // 004D5439 mov [esp+0x9C], edi
    CallAt(c, 0x0011D640, 0x004D5445);  // 004D5440 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_004D54AE;  // 004D5447 jz 0x004D54AE
    c.eax = c.esp + 0xCu;  // 004D5449 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 004D544D push eax
    Push(c, c.esi);  // 004D544E push esi
    CallAt(c, R32(0x922888u), 0x004D5455);  // 004D544F call [0x00922888]
    c.esp = c.esp + 0x8u;  // 004D5455 add esp, 0x08
    c.eax = 0x1EAC1477u;  // 004D5458 mov eax, 0x1EAC1477
    Push(c, c.eax);  // 004D545D push eax
    Push(c, c.ecx);  // 004D545E push ecx
    c.eax = c.esp;  // 004D545F mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004D5461 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 004D5465 mov [eax], esi
    CallAt(c, 0x0011E570, 0x004D546C);  // 004D5467 call 0x0011E570
    c.ecx = R32(c.esp + 0x14u);  // 004D546C mov ecx, [esp+0x14]
    Push(c, 0x93DFF1D7u);  // 004D5470 push 0x93DFF1D7
    Push(c, c.ecx);  // 004D5475 push ecx
    CallAt(c, R32(0x922980u), 0x004D547C);  // 004D5476 call [0x00922980]
    c.ecx = R32(0x922EC0u);  // 004D547C mov ecx, [0x00922EC0]
    c.esp = c.esp + 0x10u;  // 004D5482 add esp, 0x10
    if (c.eax == c.ecx) goto loc_004D54A4;  // 004D5487 jz 0x004D54A4
    c.edx = R32(c.esp + 0xCu);  // 004D5489 mov edx, [esp+0x0C]
    Push(c, 0x93DFF1D7u);  // 004D548D push 0x93DFF1D7
    Push(c, c.edx);  // 004D5492 push edx
    CallAt(c, R32(0x922980u), 0x004D5499);  // 004D5493 call [0x00922980]
    c.esp = c.esp + 0x8u;  // 004D5499 add esp, 0x08
    if (c.eax != 0) goto loc_004D5F49;  // 004D549E jnz 0x004D5F49
loc_004D54A4:
    c.ecx = c.esp + 0xCu;  // 004D54A4 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 004D54A8 push ecx
    goto loc_004D5559;  // 004D54A9 jmp 0x004D5559
loc_004D54AE:
    c.eax = c.esp + 0x58u;  // 004D54AE lea eax, [esp+0x58]
    Push(c, c.eax);  // 004D54B2 push eax
    c.ecx = c.esp + 0x10u;  // 004D54B3 lea ecx, [esp+0x10]
    CallAt(c, 0x00119C90, 0x004D54BC);  // 004D54B7 call 0x00119C90
    Push(c, 0x7FF168u);  // 004D54BC push 0x7FF168
    Push(c, c.eax);  // 004D54C1 push eax
    W32(c.esp + 0xA4u, 0x2u);  // 004D54C2 mov dword ptr [esp+0xA4], 0x02
    CallAt(c, 0x0011D7C0, 0x004D54D2);  // 004D54CD call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004D54D2 add esp, 0x08
    c.ecx = c.esp + 0x58u;  // 004D54D5 lea ecx, [esp+0x58]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004D54D9 mov bl, al
    W32(c.esp + 0x9Cu, c.edi);  // 004D54DB mov [esp+0x9C], edi
    CallAt(c, 0x0011D640, 0x004D54E7);  // 004D54E2 call 0x0011D640
    ua = (c.ebx & 0xFF);
    c.ecx = c.esp + 0xCu;  // 004D54E9 lea ecx, [esp+0x0C]
    if (ua == 0) goto loc_004D558F;  // 004D54ED jz 0x004D558F
    Push(c, c.ecx);  // 004D54F3 push ecx
    Push(c, c.esi);  // 004D54F4 push esi
    CallAt(c, R32(0x922888u), 0x004D54FB);  // 004D54F5 call [0x00922888]
    c.esp = c.esp + 0x8u;  // 004D54FB add esp, 0x08
    c.eax = 0x1EAC1477u;  // 004D54FE mov eax, 0x1EAC1477
    Push(c, c.eax);  // 004D5503 push eax
    Push(c, c.ecx);  // 004D5504 push ecx
    c.eax = c.esp;  // 004D5505 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004D5507 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 004D550B mov [eax], esi
    CallAt(c, 0x0011E570, 0x004D5512);  // 004D550D call 0x0011E570
    c.edx = R32(c.esp + 0x14u);  // 004D5512 mov edx, [esp+0x14]
    Push(c, 0x93DFF1D7u);  // 004D5516 push 0x93DFF1D7
    Push(c, c.edx);  // 004D551B push edx
    CallAt(c, R32(0x922980u), 0x004D5522);  // 004D551C call [0x00922980]
    c.ecx = R32(0x922EC0u);  // 004D5522 mov ecx, [0x00922EC0]
    c.esp = c.esp + 0x10u;  // 004D5528 add esp, 0x10
    if (c.eax == c.ecx) goto loc_004D5554;  // 004D552D jz 0x004D5554
    c.eax = R32(c.esp + 0xCu);  // 004D552F mov eax, [esp+0x0C]
    Push(c, 0x93DFF1D7u);  // 004D5533 push 0x93DFF1D7
    Push(c, c.eax);  // 004D5538 push eax
    CallAt(c, R32(0x922980u), 0x004D553F);  // 004D5539 call [0x00922980]
    c.ecx = 0u;  // 004D553F xor ecx, ecx
    c.esp = c.esp + 0x8u;  // 004D5541 add esp, 0x08
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x2u)) ? 1u : 0u);  // 004D5547 setl cl
    c.eax = c.ecx;  // 004D554A mov eax, ecx
    if (c.eax == 0) goto loc_004D5F49;  // 004D554E jz 0x004D5F49
loc_004D5554:
    c.edx = c.esp + 0xCu;  // 004D5554 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 004D5558 push edx
loc_004D5559:
    Push(c, c.ecx);  // 004D5559 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 004D555A mov [esp+0x1C], esp
    c.eax = c.esp;  // 004D555E mov eax, esp
    Push(c, 0x4C6690u);  // 004D5560 push 0x4C6690
loc_004D5565:
    Push(c, 0x0u);  // 004D5565 push 0x00
    Push(c, 0x0u);  // 004D5567 push 0x00
    Push(c, 0x0u);  // 004D5569 push 0x00
    Push(c, 0x0u);  // 004D556B push 0x00
    W32(c.eax, c.esi);  // 004D556D mov [eax], esi
    CallAt(c, 0x004B04F0, 0x004D5574);  // 004D556F call 0x004B04F0
    c.esp = c.esp + 0x1Cu;  // 004D5574 add esp, 0x1C
    c.ecx = R32(c.esp + 0x94u);  // 004D5577 mov ecx, [esp+0x94]
    W32(c.fs_base, c.ecx);  // 004D557E mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 004D5585 pop edi
    c.esi = Pop(c);  // 004D5586 pop esi
    c.ebx = Pop(c);  // 004D5587 pop ebx
    c.esp = c.esp + 0x94u;  // 004D5588 add esp, 0x94
    return Ret(c);  // 004D558E ret
loc_004D558F:
    c.edx = c.esp + 0x7Cu;  // 004D558F lea edx, [esp+0x7C]
    Push(c, c.edx);  // 004D5593 push edx
    CallAt(c, 0x00119C90, 0x004D5599);  // 004D5594 call 0x00119C90
    Push(c, 0x7FF154u);  // 004D5599 push 0x7FF154
    Push(c, c.eax);  // 004D559E push eax
    W32(c.esp + 0xA4u, 0x3u);  // 004D559F mov dword ptr [esp+0xA4], 0x03
    CallAt(c, 0x0011D7C0, 0x004D55AF);  // 004D55AA call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004D55AF add esp, 0x08
    c.ecx = c.esp + 0x7Cu;  // 004D55B2 lea ecx, [esp+0x7C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004D55B6 mov bl, al
    W32(c.esp + 0x9Cu, c.edi);  // 004D55B8 mov [esp+0x9C], edi
    CallAt(c, 0x0011D640, 0x004D55C4);  // 004D55BF call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 004D55C6 jz 0x004D562B
        c.eax = c.esp + 0xCu;  // 004D55C8 lea eax, [esp+0x0C]
        Push(c, c.eax);  // 004D55CC push eax
        Push(c, c.esi);  // 004D55CD push esi
        CallAt(c, R32(0x922888u), 0x004D55D4);  // 004D55CE call [0x00922888]
        c.esp = c.esp + 0x8u;  // 004D55D4 add esp, 0x08
        c.eax = 0x1EAC1477u;  // 004D55D7 mov eax, 0x1EAC1477
        Push(c, c.eax);  // 004D55DC push eax
        Push(c, c.ecx);  // 004D55DD push ecx
        c.eax = c.esp;  // 004D55DE mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 004D55E0 mov [esp+0x18], esp
        W32(c.eax, c.esi);  // 004D55E4 mov [eax], esi
        CallAt(c, 0x0011E570, 0x004D55EB);  // 004D55E6 call 0x0011E570
        c.ecx = R32(c.esp + 0x14u);  // 004D55EB mov ecx, [esp+0x14]
        Push(c, 0x93DFF1D7u);  // 004D55EF push 0x93DFF1D7
        Push(c, c.ecx);  // 004D55F4 push ecx
        CallAt(c, R32(0x922980u), 0x004D55FB);  // 004D55F5 call [0x00922980]
        c.ecx = R32(0x922EC0u);  // 004D55FB mov ecx, [0x00922EC0]
        c.esp = c.esp + 0x10u;  // 004D5601 add esp, 0x10
        if (c.eax == c.ecx) goto loc_004D602B;  // 004D5606 jz 0x004D602B
        c.edx = R32(0x922EBCu);  // 004D560C mov edx, [0x00922EBC]
        c.eax = R32(c.esp + 0xCu);  // 004D5612 mov eax, [esp+0x0C]
        Push(c, c.edx);  // 004D5616 push edx
        Push(c, 0x93DFF1D7u);  // 004D5617 push 0x93DFF1D7
        Push(c, c.eax);  // 004D561C push eax
        CallAt(c, R32(0x92297Cu), 0x004D5623);  // 004D561D call [0x0092297C]
        c.esp = c.esp + 0xCu;  // 004D5623 add esp, 0x0C
        goto loc_004D5F49;  // 004D5626 jmp 0x004D5F49
    }
    c.ecx = c.esp + 0x70u;  // 004D562B lea ecx, [esp+0x70]
    Push(c, c.ecx);  // 004D562F push ecx
    c.ecx = c.esp + 0x10u;  // 004D5630 lea ecx, [esp+0x10]
    CallAt(c, 0x00119C90, 0x004D5639);  // 004D5634 call 0x00119C90
    Push(c, 0x7FF144u);  // 004D5639 push 0x7FF144
    Push(c, c.eax);  // 004D563E push eax
    W32(c.esp + 0xA4u, 0x4u);  // 004D563F mov dword ptr [esp+0xA4], 0x04
    CallAt(c, 0x0011D7C0, 0x004D564F);  // 004D564A call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004D564F add esp, 0x08
    c.ecx = c.esp + 0x70u;  // 004D5652 lea ecx, [esp+0x70]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004D5656 mov bl, al
    W32(c.esp + 0x9Cu, c.edi);  // 004D5658 mov [esp+0x9C], edi
    CallAt(c, 0x0011D640, 0x004D5664);  // 004D565F call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 004D5666 jz 0x004D56C6
        c.edx = c.esp + 0xCu;  // 004D5668 lea edx, [esp+0x0C]
        Push(c, c.edx);  // 004D566C push edx
        Push(c, c.esi);  // 004D566D push esi
        CallAt(c, R32(0x922888u), 0x004D5674);  // 004D566E call [0x00922888]
        c.esp = c.esp + 0x8u;  // 004D5674 add esp, 0x08
        c.eax = 0x1EAC1477u;  // 004D5677 mov eax, 0x1EAC1477
        Push(c, c.eax);  // 004D567C push eax
        Push(c, c.ecx);  // 004D567D push ecx
        c.eax = c.esp;  // 004D567E mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 004D5680 mov [esp+0x18], esp
        W32(c.eax, c.esi);  // 004D5684 mov [eax], esi
        CallAt(c, 0x0011E570, 0x004D568B);  // 004D5686 call 0x0011E570
        c.eax = R32(c.esp + 0x14u);  // 004D568B mov eax, [esp+0x14]
        Push(c, 0x93DFF1D7u);  // 004D568F push 0x93DFF1D7
        Push(c, c.eax);  // 004D5694 push eax
        CallAt(c, R32(0x922980u), 0x004D569B);  // 004D5695 call [0x00922980]
        c.ecx = R32(0x922EC0u);  // 004D569B mov ecx, [0x00922EC0]
        c.esp = c.esp + 0x10u;  // 004D56A1 add esp, 0x10
        if (c.eax != c.ecx) goto loc_004D54A4;  // 004D56A6 jnz 0x004D54A4
        c.ecx = R32(c.esp + 0xCu);  // 004D56AC mov ecx, [esp+0x0C]
        Push(c, 0x0u);  // 004D56B0 push 0x00
        Push(c, 0x93DFF1D7u);  // 004D56B2 push 0x93DFF1D7
        Push(c, c.ecx);  // 004D56B7 push ecx
        CallAt(c, R32(0x92297Cu), 0x004D56BE);  // 004D56B8 call [0x0092297C]
        c.esp = c.esp + 0xCu;  // 004D56BE add esp, 0x0C
        goto loc_004D5F49;  // 004D56C1 jmp 0x004D5F49
    }
    c.edx = c.esp + 0x2Cu;  // 004D56C6 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 004D56CA push edx
    c.ecx = c.esp + 0x10u;  // 004D56CB lea ecx, [esp+0x10]
    CallAt(c, 0x00119C90, 0x004D56D4);  // 004D56CF call 0x00119C90
    Push(c, 0x7FF130u);  // 004D56D4 push 0x7FF130
    Push(c, c.eax);  // 004D56D9 push eax
    W32(c.esp + 0xA4u, 0x5u);  // 004D56DA mov dword ptr [esp+0xA4], 0x05
    CallAt(c, 0x0011D7C0, 0x004D56EA);  // 004D56E5 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004D56EA add esp, 0x08
    c.ecx = c.esp + 0x2Cu;  // 004D56ED lea ecx, [esp+0x2C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004D56F1 mov bl, al
    W32(c.esp + 0x9Cu, c.edi);  // 004D56F3 mov [esp+0x9C], edi
    CallAt(c, 0x0011D640, 0x004D56FF);  // 004D56FA call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 004D5701 jz 0x004D5742
        c.eax = c.esp + 0xCu;  // 004D5703 lea eax, [esp+0x0C]
        Push(c, c.eax);  // 004D5707 push eax
        Push(c, c.esi);  // 004D5708 push esi
        CallAt(c, R32(0x922888u), 0x004D570F);  // 004D5709 call [0x00922888]
        c.esp = c.esp + 0x8u;  // 004D570F add esp, 0x08
        c.eax = 0x1EAC1477u;  // 004D5712 mov eax, 0x1EAC1477
        Push(c, c.eax);  // 004D5717 push eax
        Push(c, c.ecx);  // 004D5718 push ecx
        c.eax = c.esp;  // 004D5719 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 004D571B mov [esp+0x18], esp
        W32(c.eax, c.esi);  // 004D571F mov [eax], esi
        CallAt(c, 0x0011E570, 0x004D5726);  // 004D5721 call 0x0011E570
        c.ecx = R32(0x921D6Cu);  // 004D5726 mov ecx, [0x00921D6C]
        c.eax = R32(c.ecx + 0x858u);  // 004D572C mov eax, [ecx+0x858]
        c.esp = c.esp + 0x8u;  // 004D5732 add esp, 0x08
        if (c.esi != c.eax) goto loc_004D5554;  // 004D5737 jnz 0x004D5554
        goto loc_004D5F49;  // 004D573D jmp 0x004D5F49
    }
    c.edx = c.esp + 0x6Cu;  // 004D5742 lea edx, [esp+0x6C]
    Push(c, c.edx);  // 004D5746 push edx
    c.ecx = c.esp + 0x10u;  // 004D5747 lea ecx, [esp+0x10]
    CallAt(c, 0x00119C90, 0x004D5750);  // 004D574B call 0x00119C90
    Push(c, 0x7FD18Cu);  // 004D5750 push 0x7FD18C
    Push(c, c.eax);  // 004D5755 push eax
    W32(c.esp + 0xA4u, 0x6u);  // 004D5756 mov dword ptr [esp+0xA4], 0x06
    CallAt(c, 0x0011D7C0, 0x004D5766);  // 004D5761 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004D5766 add esp, 0x08
    c.ecx = c.esp + 0x6Cu;  // 004D5769 lea ecx, [esp+0x6C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004D576D mov bl, al
    W32(c.esp + 0x9Cu, c.edi);  // 004D576F mov [esp+0x9C], edi
    CallAt(c, 0x0011D640, 0x004D577B);  // 004D5776 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 004D577D jz 0x004D57AF
        c.eax = c.esp + 0xCu;  // 004D577F lea eax, [esp+0x0C]
        Push(c, c.eax);  // 004D5783 push eax
        Push(c, c.esi);  // 004D5784 push esi
        CallAt(c, R32(0x922888u), 0x004D578B);  // 004D5785 call [0x00922888]
        c.esp = c.esp + 0x8u;  // 004D578B add esp, 0x08
        c.eax = 0x1EAC1477u;  // 004D578E mov eax, 0x1EAC1477
        Push(c, c.eax);  // 004D5793 push eax
        Push(c, c.ecx);  // 004D5794 push ecx
        c.eax = c.esp;  // 004D5795 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 004D5797 mov [esp+0x18], esp
        W32(c.eax, c.esi);  // 004D579B mov [eax], esi
        CallAt(c, 0x0011E570, 0x004D57A2);  // 004D579D call 0x0011E570
        c.esp = c.esp + 0x8u;  // 004D57A2 add esp, 0x08
        c.ecx = c.esp + 0xCu;  // 004D57A5 lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 004D57A9 push ecx
        goto loc_004D584C;  // 004D57AA jmp 0x004D584C
    }
    c.edx = c.esp + 0x34u;  // 004D57AF lea edx, [esp+0x34]
    Push(c, c.edx);  // 004D57B3 push edx
    c.ecx = c.esp + 0x10u;  // 004D57B4 lea ecx, [esp+0x10]
    CallAt(c, 0x00119C90, 0x004D57BD);  // 004D57B8 call 0x00119C90
    Push(c, 0x7FF11Cu);  // 004D57BD push 0x7FF11C
    Push(c, c.eax);  // 004D57C2 push eax
    W32(c.esp + 0xA4u, 0x7u);  // 004D57C3 mov dword ptr [esp+0xA4], 0x07
    CallAt(c, 0x0011D7C0, 0x004D57D3);  // 004D57CE call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004D57D3 add esp, 0x08
    c.ecx = c.esp + 0x34u;  // 004D57D6 lea ecx, [esp+0x34]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004D57DA mov bl, al
    W32(c.esp + 0x9Cu, c.edi);  // 004D57DC mov [esp+0x9C], edi
    CallAt(c, 0x0011D640, 0x004D57E8);  // 004D57E3 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_004D5887;  // 004D57EA jz 0x004D5887
    c.eax = c.esp + 0xCu;  // 004D57F0 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 004D57F4 push eax
    Push(c, c.esi);  // 004D57F5 push esi
    CallAt(c, R32(0x922888u), 0x004D57FC);  // 004D57F6 call [0x00922888]
    c.esp = c.esp + 0x8u;  // 004D57FC add esp, 0x08
    c.eax = 0x1EAC1477u;  // 004D57FF mov eax, 0x1EAC1477
    Push(c, c.eax);  // 004D5804 push eax
    Push(c, c.ecx);  // 004D5805 push ecx
    c.eax = c.esp;  // 004D5806 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004D5808 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 004D580C mov [eax], esi
    CallAt(c, 0x0011E570, 0x004D5813);  // 004D580E call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004D5813 add esp, 0x08
    c.ecx = c.esp + 0x80u;  // 004D5816 lea ecx, [esp+0x80]
    Push(c, c.ecx);  // 004D581D push ecx
    c.ecx = c.esp + 0x10u;  // 004D581E lea ecx, [esp+0x10]
    CallAt(c, 0x0011B7F0, 0x004D5827);  // 004D5822 call 0x0011B7F0
    c.eax = R32(c.eax);  // 004D5827 mov eax, [eax]
    if (c.eax == R32(0x922EC0u)) goto loc_004D586C;  // 004D582F jz 0x004D586C
    c.edx = c.esp + 0x84u;  // 004D5831 lea edx, [esp+0x84]
    Push(c, c.edx);  // 004D5838 push edx
    c.ecx = c.esp + 0x10u;  // 004D5839 lea ecx, [esp+0x10]
    CallAt(c, 0x0011B7F0, 0x004D5842);  // 004D583D call 0x0011B7F0
    if (R32(c.eax) == 0x0u) goto loc_004D586C;  // 004D5845 jz 0x004D586C
    c.eax = c.esp + 0xCu;  // 004D5847 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 004D584B push eax
loc_004D584C:
    Push(c, c.ecx);  // 004D584C push ecx
    c.eax = c.esp;  // 004D584D mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004D584F mov [esp+0x18], esp
    Push(c, 0x4B7600u);  // 004D5853 push 0x4B7600
    Push(c, 0x0u);  // 004D5858 push 0x00
    Push(c, 0x0u);  // 004D585A push 0x00
    Push(c, 0x0u);  // 004D585C push 0x00
    Push(c, 0x0u);  // 004D585E push 0x00
    W32(c.eax, c.esi);  // 004D5860 mov [eax], esi
    CallAt(c, 0x004B04F0, 0x004D5867);  // 004D5862 call 0x004B04F0
    goto loc_004D5F46;  // 004D5867 jmp 0x004D5F46
loc_004D586C:
    c.ecx = c.esp + 0x10u;  // 004D586C lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004D5870 push ecx
    c.ecx = c.esp + 0x10u;  // 004D5871 lea ecx, [esp+0x10]
    W32(c.esp + 0x14u, 0x1u);  // 004D5875 mov dword ptr [esp+0x14], 0x01
    CallAt(c, 0x0011B7D0, 0x004D5882);  // 004D587D call 0x0011B7D0
    goto loc_004D5F49;  // 004D5882 jmp 0x004D5F49
loc_004D5887:
    c.edx = c.esp + 0x3Cu;  // 004D5887 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 004D588B push edx
    c.ecx = c.esp + 0x10u;  // 004D588C lea ecx, [esp+0x10]
    CallAt(c, 0x00119C90, 0x004D5895);  // 004D5890 call 0x00119C90
    Push(c, 0x7FF110u);  // 004D5895 push 0x7FF110
    Push(c, c.eax);  // 004D589A push eax
    W32(c.esp + 0xA4u, 0x8u);  // 004D589B mov dword ptr [esp+0xA4], 0x08
    CallAt(c, 0x0011D7C0, 0x004D58AB);  // 004D58A6 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004D58AB add esp, 0x08
    c.ecx = c.esp + 0x3Cu;  // 004D58AE lea ecx, [esp+0x3C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004D58B2 mov bl, al
    W32(c.esp + 0x9Cu, c.edi);  // 004D58B4 mov [esp+0x9C], edi
    CallAt(c, 0x0011D640, 0x004D58C0);  // 004D58BB call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 004D58C2 jz 0x004D5948
        c.eax = c.esp + 0xCu;  // 004D58C8 lea eax, [esp+0x0C]
        Push(c, c.eax);  // 004D58CC push eax
        Push(c, c.esi);  // 004D58CD push esi
        CallAt(c, R32(0x922888u), 0x004D58D4);  // 004D58CE call [0x00922888]
        c.esp = c.esp + 0x8u;  // 004D58D4 add esp, 0x08
        c.eax = 0x1EAC1477u;  // 004D58D7 mov eax, 0x1EAC1477
        Push(c, c.eax);  // 004D58DC push eax
        Push(c, c.ecx);  // 004D58DD push ecx
        c.eax = c.esp;  // 004D58DE mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 004D58E0 mov [esp+0x18], esp
        W32(c.eax, c.esi);  // 004D58E4 mov [eax], esi
        CallAt(c, 0x0011E570, 0x004D58EB);  // 004D58E6 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 004D58EB add esp, 0x08
        c.ecx = c.esp + 0x88u;  // 004D58EE lea ecx, [esp+0x88]
        Push(c, c.ecx);  // 004D58F5 push ecx
        c.ecx = c.esp + 0x10u;  // 004D58F6 lea ecx, [esp+0x10]
        CallAt(c, 0x0011B7F0, 0x004D58FF);  // 004D58FA call 0x0011B7F0
        c.eax = R32(c.eax);  // 004D58FF mov eax, [eax]
        if (c.eax != R32(0x922EC0u)) {  // 004D5907 jz 0x004D5923
            c.edx = c.esp + 0x8Cu;  // 004D5909 lea edx, [esp+0x8C]
            Push(c, c.edx);  // 004D5910 push edx
            c.ecx = c.esp + 0x10u;  // 004D5911 lea ecx, [esp+0x10]
            CallAt(c, 0x0011B7F0, 0x004D591A);  // 004D5915 call 0x0011B7F0
            if (R32(c.eax) != 0x0u) goto loc_004D5F49;  // 004D591D jnz 0x004D5F49
        }
        c.eax = c.esp + 0xCu;  // 004D5923 lea eax, [esp+0x0C]
        Push(c, c.eax);  // 004D5927 push eax
        Push(c, c.ecx);  // 004D5928 push ecx
        c.eax = c.esp;  // 004D5929 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 004D592B mov [esp+0x18], esp
        Push(c, 0x4D4400u);  // 004D592F push 0x4D4400
        Push(c, 0x0u);  // 004D5934 push 0x00
        Push(c, 0x0u);  // 004D5936 push 0x00
        Push(c, 0x0u);  // 004D5938 push 0x00
        Push(c, 0x0u);  // 004D593A push 0x00
        W32(c.eax, c.esi);  // 004D593C mov [eax], esi
        CallAt(c, 0x004B04F0, 0x004D5943);  // 004D593E call 0x004B04F0
        goto loc_004D5F46;  // 004D5943 jmp 0x004D5F46
    }
    c.ecx = c.esp + 0x68u;  // 004D5948 lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 004D594C push ecx
    c.ecx = c.esp + 0x10u;  // 004D594D lea ecx, [esp+0x10]
    CallAt(c, 0x00119C90, 0x004D5956);  // 004D5951 call 0x00119C90
    Push(c, 0x7FF100u);  // 004D5956 push 0x7FF100
    Push(c, c.eax);  // 004D595B push eax
    W32(c.esp + 0xA4u, 0x9u);  // 004D595C mov dword ptr [esp+0xA4], 0x09
    CallAt(c, 0x0011D7C0, 0x004D596C);  // 004D5967 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004D596C add esp, 0x08
    c.ecx = c.esp + 0x68u;  // 004D596F lea ecx, [esp+0x68]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004D5973 mov bl, al
    W32(c.esp + 0x9Cu, c.edi);  // 004D5975 mov [esp+0x9C], edi
    CallAt(c, 0x0011D640, 0x004D5981);  // 004D597C call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 004D5983 jz 0x004D59FF
        c.edx = c.esp + 0xCu;  // 004D5985 lea edx, [esp+0x0C]
        Push(c, c.edx);  // 004D5989 push edx
        Push(c, c.esi);  // 004D598A push esi
        CallAt(c, R32(0x922888u), 0x004D5991);  // 004D598B call [0x00922888]
        c.esp = c.esp + 0x8u;  // 004D5991 add esp, 0x08
        c.eax = 0x1EAC1477u;  // 004D5994 mov eax, 0x1EAC1477
        Push(c, c.eax);  // 004D5999 push eax
        Push(c, c.ecx);  // 004D599A push ecx
        c.eax = c.esp;  // 004D599B mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 004D599D mov [esp+0x18], esp
        W32(c.eax, c.esi);  // 004D59A1 mov [eax], esi
        CallAt(c, 0x0011E570, 0x004D59A8);  // 004D59A3 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 004D59A8 add esp, 0x08
        c.eax = c.esp + 0x20u;  // 004D59AB lea eax, [esp+0x20]
        Push(c, c.eax);  // 004D59AF push eax
        c.ecx = c.esp + 0x10u;  // 004D59B0 lea ecx, [esp+0x10]
        CallAt(c, 0x0011B7F0, 0x004D59B9);  // 004D59B4 call 0x0011B7F0
        c.eax = R32(c.eax);  // 004D59B9 mov eax, [eax]
        if (c.eax != R32(0x922EC0u)) {  // 004D59C1 jz 0x004D59DA
            c.ecx = c.esp + 0x14u;  // 004D59C3 lea ecx, [esp+0x14]
            Push(c, c.ecx);  // 004D59C7 push ecx
            c.ecx = c.esp + 0x10u;  // 004D59C8 lea ecx, [esp+0x10]
            CallAt(c, 0x0011B7F0, 0x004D59D1);  // 004D59CC call 0x0011B7F0
            if (R32(c.eax) != 0x0u) goto loc_004D5F49;  // 004D59D4 jnz 0x004D5F49
        }
        c.edx = c.esp + 0xCu;  // 004D59DA lea edx, [esp+0x0C]
        Push(c, c.edx);  // 004D59DE push edx
        Push(c, c.ecx);  // 004D59DF push ecx
        c.eax = c.esp;  // 004D59E0 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 004D59E2 mov [esp+0x18], esp
        Push(c, 0x4B76E0u);  // 004D59E6 push 0x4B76E0
        Push(c, 0x0u);  // 004D59EB push 0x00
        Push(c, 0x0u);  // 004D59ED push 0x00
        Push(c, 0x0u);  // 004D59EF push 0x00
        Push(c, 0x0u);  // 004D59F1 push 0x00
        W32(c.eax, c.esi);  // 004D59F3 mov [eax], esi
        CallAt(c, 0x004B04F0, 0x004D59FA);  // 004D59F5 call 0x004B04F0
        goto loc_004D5F46;  // 004D59FA jmp 0x004D5F46
    }
    c.eax = c.esp + 0x44u;  // 004D59FF lea eax, [esp+0x44]
    Push(c, c.eax);  // 004D5A03 push eax
    c.ecx = c.esp + 0x10u;  // 004D5A04 lea ecx, [esp+0x10]
    CallAt(c, 0x00119C90, 0x004D5A0D);  // 004D5A08 call 0x00119C90
    Push(c, 0x7FE754u);  // 004D5A0D push 0x7FE754
    Push(c, c.eax);  // 004D5A12 push eax
    W32(c.esp + 0xA4u, 0xAu);  // 004D5A13 mov dword ptr [esp+0xA4], 0x0A
    CallAt(c, 0x0011D7C0, 0x004D5A23);  // 004D5A1E call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004D5A23 add esp, 0x08
    c.ecx = c.esp + 0x44u;  // 004D5A26 lea ecx, [esp+0x44]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004D5A2A mov bl, al
    W32(c.esp + 0x9Cu, c.edi);  // 004D5A2C mov [esp+0x9C], edi
    CallAt(c, 0x0011D640, 0x004D5A38);  // 004D5A33 call 0x0011D640
    ua = (c.ebx & 0xFF);
    c.ecx = c.esp + 0xCu;  // 004D5A3A lea ecx, [esp+0x0C]
    if (ua != 0) {  // 004D5A3E jz 0x004D5A8F
        Push(c, c.ecx);  // 004D5A40 push ecx
        Push(c, c.esi);  // 004D5A41 push esi
        CallAt(c, R32(0x922888u), 0x004D5A48);  // 004D5A42 call [0x00922888]
        c.esp = c.esp + 0x8u;  // 004D5A48 add esp, 0x08
        c.eax = 0x1EAC1477u;  // 004D5A4B mov eax, 0x1EAC1477
        Push(c, c.eax);  // 004D5A50 push eax
        Push(c, c.ecx);  // 004D5A51 push ecx
        c.eax = c.esp;  // 004D5A52 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 004D5A54 mov [esp+0x18], esp
        W32(c.eax, c.esi);  // 004D5A58 mov [eax], esi
        CallAt(c, 0x0011E570, 0x004D5A5F);  // 004D5A5A call 0x0011E570
        c.edx = c.esp + 0xACu;  // 004D5A5F lea edx, [esp+0xAC]
        Push(c, 0x7FE754u);  // 004D5A66 push 0x7FE754
        Push(c, c.edx);  // 004D5A6B push edx
        CallAt(c, 0x0011A780, 0x004D5A71);  // 004D5A6C call 0x0011A780
        c.esp = c.esp + 0xCu;  // 004D5A71 add esp, 0x0C
        c.eax = c.esp;  // 004D5A74 mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 004D5A76 mov [esp+0x14], esp
        W32(c.eax, c.esi);  // 004D5A7A mov [eax], esi
        CallAt(c, 0x001297F0, 0x004D5A81);  // 004D5A7C call 0x001297F0
        c.esp = c.esp + 0x4u;  // 004D5A81 add esp, 0x04
        W32(c.eax, 0x0u);  // 004D5A84 mov dword ptr [eax], 0x00
        goto loc_004D5F49;  // 004D5A8A jmp 0x004D5F49
    }
    c.eax = c.esp + 0x78u;  // 004D5A8F lea eax, [esp+0x78]
    Push(c, c.eax);  // 004D5A93 push eax
    CallAt(c, 0x00119C90, 0x004D5A99);  // 004D5A94 call 0x00119C90
    Push(c, 0x7FF0F4u);  // 004D5A99 push 0x7FF0F4
    Push(c, c.eax);  // 004D5A9E push eax
    W32(c.esp + 0xA4u, 0xBu);  // 004D5A9F mov dword ptr [esp+0xA4], 0x0B
    CallAt(c, 0x0011D7C0, 0x004D5AAF);  // 004D5AAA call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004D5AAF add esp, 0x08
    c.ecx = c.esp + 0x78u;  // 004D5AB2 lea ecx, [esp+0x78]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004D5AB6 mov bl, al
    W32(c.esp + 0x9Cu, c.edi);  // 004D5AB8 mov [esp+0x9C], edi
    CallAt(c, 0x0011D640, 0x004D5AC4);  // 004D5ABF call 0x0011D640
    ua = (c.ebx & 0xFF);
    c.ecx = c.esp + 0xCu;  // 004D5AC6 lea ecx, [esp+0x0C]
    if (ua == 0) goto loc_004D5B14;  // 004D5ACA jz 0x004D5B14
    Push(c, c.ecx);  // 004D5ACC push ecx
    Push(c, c.esi);  // 004D5ACD push esi
    CallAt(c, R32(0x922888u), 0x004D5AD4);  // 004D5ACE call [0x00922888]
    c.esp = c.esp + 0x8u;  // 004D5AD4 add esp, 0x08
    c.eax = 0x1EAC1477u;  // 004D5AD7 mov eax, 0x1EAC1477
    Push(c, c.eax);  // 004D5ADC push eax
    Push(c, c.ecx);  // 004D5ADD push ecx
    c.eax = c.esp;  // 004D5ADE mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004D5AE0 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 004D5AE4 mov [eax], esi
    CallAt(c, 0x0011E570, 0x004D5AEB);  // 004D5AE6 call 0x0011E570
    c.eax = R32(0x921D6Cu);  // 004D5AEB mov eax, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004D5AF0 add esp, 0x08
    if (c.eax != 0) {  // 004D5AF5 jz 0x004D5AFC
        c.eax = c.eax + 0x4u;  // 004D5AF7 add eax, 0x04
        goto loc_004D5AFE;  // 004D5AFA jmp 0x004D5AFE
    }
    c.eax = 0u;  // 004D5AFC xor eax, eax
loc_004D5AFE:
    c.eax = R32(c.eax);  // 004D5AFE mov eax, [eax]
    Push(c, 0x674430F8u);  // 004D5B00 push 0x674430F8
    Push(c, c.eax);  // 004D5B05 push eax
    CallAt(c, R32(0x9221A4u), 0x004D5B0C);  // 004D5B06 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 004D5B0C add esp, 0x08
    goto loc_004D5F49;  // 004D5B0F jmp 0x004D5F49
loc_004D5B14:
    c.edx = c.esp + 0x4Cu;  // 004D5B14 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 004D5B18 push edx
    CallAt(c, 0x00119C90, 0x004D5B1E);  // 004D5B19 call 0x00119C90
    Push(c, 0x7FF0E8u);  // 004D5B1E push 0x7FF0E8
    Push(c, c.eax);  // 004D5B23 push eax
    W32(c.esp + 0xA4u, 0xCu);  // 004D5B24 mov dword ptr [esp+0xA4], 0x0C
    CallAt(c, 0x0011D7C0, 0x004D5B34);  // 004D5B2F call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004D5B34 add esp, 0x08
    c.ecx = c.esp + 0x4Cu;  // 004D5B37 lea ecx, [esp+0x4C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004D5B3B mov bl, al
    W32(c.esp + 0x9Cu, c.edi);  // 004D5B3D mov [esp+0x9C], edi
    CallAt(c, 0x0011D640, 0x004D5B49);  // 004D5B44 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_004D5B99;  // 004D5B4B jz 0x004D5B99
    c.eax = c.esp + 0xCu;  // 004D5B4D lea eax, [esp+0x0C]
    Push(c, c.eax);  // 004D5B51 push eax
    Push(c, c.esi);  // 004D5B52 push esi
    CallAt(c, R32(0x922888u), 0x004D5B59);  // 004D5B53 call [0x00922888]
    c.esp = c.esp + 0x8u;  // 004D5B59 add esp, 0x08
    c.eax = 0x1EAC1477u;  // 004D5B5C mov eax, 0x1EAC1477
    Push(c, c.eax);  // 004D5B61 push eax
    Push(c, c.ecx);  // 004D5B62 push ecx
    c.eax = c.esp;  // 004D5B63 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004D5B65 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 004D5B69 mov [eax], esi
    CallAt(c, 0x0011E570, 0x004D5B70);  // 004D5B6B call 0x0011E570
    c.eax = R32(0x921D6Cu);  // 004D5B70 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004D5B75 add esp, 0x08
    if (c.eax != 0) {  // 004D5B7A jz 0x004D5B81
        c.eax = c.eax + 0x4u;  // 004D5B7C add eax, 0x04
        goto loc_004D5B83;  // 004D5B7F jmp 0x004D5B83
    }
    c.eax = 0u;  // 004D5B81 xor eax, eax
loc_004D5B83:
    c.eax = R32(c.eax);  // 004D5B83 mov eax, [eax]
    Push(c, 0x674450F8u);  // 004D5B85 push 0x674450F8
    Push(c, c.eax);  // 004D5B8A push eax
    CallAt(c, R32(0x9221A4u), 0x004D5B91);  // 004D5B8B call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 004D5B91 add esp, 0x08
    goto loc_004D5F49;  // 004D5B94 jmp 0x004D5F49
loc_004D5B99:
    c.ecx = c.esp + 0x24u;  // 004D5B99 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 004D5B9D push ecx
    c.ecx = c.esp + 0x10u;  // 004D5B9E lea ecx, [esp+0x10]
    CallAt(c, 0x00119C90, 0x004D5BA7);  // 004D5BA2 call 0x00119C90
    Push(c, 0x7FF0DCu);  // 004D5BA7 push 0x7FF0DC
    Push(c, c.eax);  // 004D5BAC push eax
    W32(c.esp + 0xA4u, 0xDu);  // 004D5BAD mov dword ptr [esp+0xA4], 0x0D
    CallAt(c, 0x0011D7C0, 0x004D5BBD);  // 004D5BB8 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004D5BBD add esp, 0x08
    c.ecx = c.esp + 0x24u;  // 004D5BC0 lea ecx, [esp+0x24]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004D5BC4 mov bl, al
    W32(c.esp + 0x9Cu, c.edi);  // 004D5BC6 mov [esp+0x9C], edi
    CallAt(c, 0x0011D640, 0x004D5BD2);  // 004D5BCD call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_004D5C22;  // 004D5BD4 jz 0x004D5C22
    c.edx = c.esp + 0xCu;  // 004D5BD6 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 004D5BDA push edx
    Push(c, c.esi);  // 004D5BDB push esi
    CallAt(c, R32(0x922888u), 0x004D5BE2);  // 004D5BDC call [0x00922888]
    c.esp = c.esp + 0x8u;  // 004D5BE2 add esp, 0x08
    c.eax = 0x1EAC1477u;  // 004D5BE5 mov eax, 0x1EAC1477
    Push(c, c.eax);  // 004D5BEA push eax
    Push(c, c.ecx);  // 004D5BEB push ecx
    c.eax = c.esp;  // 004D5BEC mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004D5BEE mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 004D5BF2 mov [eax], esi
    CallAt(c, 0x0011E570, 0x004D5BF9);  // 004D5BF4 call 0x0011E570
    c.eax = R32(0x921D6Cu);  // 004D5BF9 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004D5BFE add esp, 0x08
    if (c.eax != 0) {  // 004D5C03 jz 0x004D5C0A
        c.eax = c.eax + 0x4u;  // 004D5C05 add eax, 0x04
        goto loc_004D5C0C;  // 004D5C08 jmp 0x004D5C0C
    }
    c.eax = 0u;  // 004D5C0A xor eax, eax
loc_004D5C0C:
    c.eax = R32(c.eax);  // 004D5C0C mov eax, [eax]
    Push(c, 0xF9A6C795u);  // 004D5C0E push 0xF9A6C795
    Push(c, c.eax);  // 004D5C13 push eax
    CallAt(c, R32(0x9221A4u), 0x004D5C1A);  // 004D5C14 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 004D5C1A add esp, 0x08
    goto loc_004D5F49;  // 004D5C1D jmp 0x004D5F49
loc_004D5C22:
    c.eax = c.esp + 0x54u;  // 004D5C22 lea eax, [esp+0x54]
    Push(c, c.eax);  // 004D5C26 push eax
    c.ecx = c.esp + 0x10u;  // 004D5C27 lea ecx, [esp+0x10]
    CallAt(c, 0x00119C90, 0x004D5C30);  // 004D5C2B call 0x00119C90
    Push(c, 0x7FE728u);  // 004D5C30 push 0x7FE728
    Push(c, c.eax);  // 004D5C35 push eax
    W32(c.esp + 0xA4u, 0xEu);  // 004D5C36 mov dword ptr [esp+0xA4], 0x0E
    CallAt(c, 0x0011D7C0, 0x004D5C46);  // 004D5C41 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004D5C46 add esp, 0x08
    c.ecx = c.esp + 0x54u;  // 004D5C49 lea ecx, [esp+0x54]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004D5C4D mov bl, al
    W32(c.esp + 0x9Cu, c.edi);  // 004D5C4F mov [esp+0x9C], edi
    CallAt(c, 0x0011D640, 0x004D5C5B);  // 004D5C56 call 0x0011D640
    ua = (c.ebx & 0xFF);
    c.ecx = c.esp + 0xCu;  // 004D5C5D lea ecx, [esp+0x0C]
    if (ua != 0) {  // 004D5C61 jz 0x004D5C9A
        Push(c, c.ecx);  // 004D5C63 push ecx
        Push(c, c.esi);  // 004D5C64 push esi
        CallAt(c, R32(0x922888u), 0x004D5C6B);  // 004D5C65 call [0x00922888]
        c.esp = c.esp + 0x8u;  // 004D5C6B add esp, 0x08
        c.eax = 0x1EAC1477u;  // 004D5C6E mov eax, 0x1EAC1477
        Push(c, c.eax);  // 004D5C73 push eax
        Push(c, c.ecx);  // 004D5C74 push ecx
        c.eax = c.esp;  // 004D5C75 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 004D5C77 mov [esp+0x18], esp
        W32(c.eax, c.esi);  // 004D5C7B mov [eax], esi
        CallAt(c, 0x0011E570, 0x004D5C82);  // 004D5C7D call 0x0011E570
        c.esp = c.esp + 0x4u;  // 004D5C82 add esp, 0x04
        c.eax = c.esp;  // 004D5C85 mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 004D5C87 mov [esp+0x14], esp
        W32(c.eax, c.esi);  // 004D5C8B mov [eax], esi
        CallAt(c, 0x004B3E80, 0x004D5C92);  // 004D5C8D call 0x004B3E80
        c.esp = c.esp + 0x4u;  // 004D5C92 add esp, 0x04
        goto loc_004D5F49;  // 004D5C95 jmp 0x004D5F49
    }
    c.edx = c.esp + 0x64u;  // 004D5C9A lea edx, [esp+0x64]
    Push(c, c.edx);  // 004D5C9E push edx
    CallAt(c, 0x00119C90, 0x004D5CA4);  // 004D5C9F call 0x00119C90
    Push(c, 0x7FE718u);  // 004D5CA4 push 0x7FE718
    Push(c, c.eax);  // 004D5CA9 push eax
    W32(c.esp + 0xA4u, 0xFu);  // 004D5CAA mov dword ptr [esp+0xA4], 0x0F
    CallAt(c, 0x0011D7C0, 0x004D5CBA);  // 004D5CB5 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004D5CBA add esp, 0x08
    c.ecx = c.esp + 0x64u;  // 004D5CBD lea ecx, [esp+0x64]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004D5CC1 mov bl, al
    W32(c.esp + 0x9Cu, c.edi);  // 004D5CC3 mov [esp+0x9C], edi
    CallAt(c, 0x0011D640, 0x004D5CCF);  // 004D5CCA call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 004D5CD1 jz 0x004D5D0E
        c.eax = c.esp + 0xCu;  // 004D5CD3 lea eax, [esp+0x0C]
        Push(c, c.eax);  // 004D5CD7 push eax
        Push(c, c.esi);  // 004D5CD8 push esi
        CallAt(c, R32(0x922888u), 0x004D5CDF);  // 004D5CD9 call [0x00922888]
        c.esp = c.esp + 0x8u;  // 004D5CDF add esp, 0x08
        c.eax = 0x1EAC1477u;  // 004D5CE2 mov eax, 0x1EAC1477
        Push(c, c.eax);  // 004D5CE7 push eax
        Push(c, c.ecx);  // 004D5CE8 push ecx
        c.eax = c.esp;  // 004D5CE9 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 004D5CEB mov [esp+0x18], esp
        W32(c.eax, c.esi);  // 004D5CEF mov [eax], esi
        CallAt(c, 0x0011E570, 0x004D5CF6);  // 004D5CF1 call 0x0011E570
        c.esp = c.esp + 0x4u;  // 004D5CF6 add esp, 0x04
        c.eax = c.esp;  // 004D5CF9 mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 004D5CFB mov [esp+0x14], esp
        W32(c.eax, c.esi);  // 004D5CFF mov [eax], esi
        CallAt(c, 0x004B7930, 0x004D5D06);  // 004D5D01 call 0x004B7930
        c.esp = c.esp + 0x4u;  // 004D5D06 add esp, 0x04
        goto loc_004D5F49;  // 004D5D09 jmp 0x004D5F49
    }
    c.ecx = c.esp + 0x5Cu;  // 004D5D0E lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 004D5D12 push ecx
    c.ecx = c.esp + 0x10u;  // 004D5D13 lea ecx, [esp+0x10]
    CallAt(c, 0x00119C90, 0x004D5D1C);  // 004D5D17 call 0x00119C90
    Push(c, 0x7FE734u);  // 004D5D1C push 0x7FE734
    Push(c, c.eax);  // 004D5D21 push eax
    W32(c.esp + 0xA4u, 0x10u);  // 004D5D22 mov dword ptr [esp+0xA4], 0x10
    CallAt(c, 0x0011D7C0, 0x004D5D32);  // 004D5D2D call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004D5D32 add esp, 0x08
    c.ecx = c.esp + 0x5Cu;  // 004D5D35 lea ecx, [esp+0x5C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004D5D39 mov bl, al
    W32(c.esp + 0x9Cu, c.edi);  // 004D5D3B mov [esp+0x9C], edi
    CallAt(c, 0x0011D640, 0x004D5D47);  // 004D5D42 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 004D5D49 jz 0x004D5D88
        c.edx = c.esp + 0xCu;  // 004D5D4B lea edx, [esp+0x0C]
        Push(c, c.edx);  // 004D5D4F push edx
        Push(c, c.esi);  // 004D5D50 push esi
        CallAt(c, R32(0x922888u), 0x004D5D57);  // 004D5D51 call [0x00922888]
        c.esp = c.esp + 0x8u;  // 004D5D57 add esp, 0x08
        c.eax = 0x1EAC1477u;  // 004D5D5A mov eax, 0x1EAC1477
        Push(c, c.eax);  // 004D5D5F push eax
        Push(c, c.ecx);  // 004D5D60 push ecx
        c.eax = c.esp;  // 004D5D61 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 004D5D63 mov [esp+0x18], esp
        W32(c.eax, c.esi);  // 004D5D67 mov [eax], esi
        CallAt(c, 0x0011E570, 0x004D5D6E);  // 004D5D69 call 0x0011E570
        LoadSS(c, 0, R32(0x83ECE8u));  // 004D5D6E movss xmm0, dword ptr [0x0083ECE8]
        c.esp = c.esp + 0x8u;  // 004D5D76 add esp, 0x08
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 004D5D79 movss [esp+0x28], xmm0
        c.eax = c.esp + 0x28u;  // 004D5D7F lea eax, [esp+0x28]
        goto loc_004D5F2A;  // 004D5D83 jmp 0x004D5F2A
    }
    c.ecx = c.esp + 0x30u;  // 004D5D88 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 004D5D8C push ecx
    c.ecx = c.esp + 0x10u;  // 004D5D8D lea ecx, [esp+0x10]
    CallAt(c, 0x00119C90, 0x004D5D96);  // 004D5D91 call 0x00119C90
    Push(c, 0x7FF0D0u);  // 004D5D96 push 0x7FF0D0
    Push(c, c.eax);  // 004D5D9B push eax
    W32(c.esp + 0xA4u, 0x11u);  // 004D5D9C mov dword ptr [esp+0xA4], 0x11
    CallAt(c, 0x0011D7C0, 0x004D5DAC);  // 004D5DA7 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004D5DAC add esp, 0x08
    c.ecx = c.esp + 0x30u;  // 004D5DAF lea ecx, [esp+0x30]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004D5DB3 mov bl, al
    W32(c.esp + 0x9Cu, c.edi);  // 004D5DB5 mov [esp+0x9C], edi
    CallAt(c, 0x0011D640, 0x004D5DC1);  // 004D5DBC call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 004D5DC3 jz 0x004D5E16
        c.edx = c.esp + 0xCu;  // 004D5DC5 lea edx, [esp+0x0C]
        Push(c, c.edx);  // 004D5DC9 push edx
        Push(c, c.esi);  // 004D5DCA push esi
        CallAt(c, R32(0x922888u), 0x004D5DD1);  // 004D5DCB call [0x00922888]
        c.esp = c.esp + 0x8u;  // 004D5DD1 add esp, 0x08
        c.eax = 0x1EAC1477u;  // 004D5DD4 mov eax, 0x1EAC1477
        Push(c, c.eax);  // 004D5DD9 push eax
        Push(c, c.ecx);  // 004D5DDA push ecx
        c.eax = c.esp;  // 004D5DDB mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 004D5DDD mov [esp+0x18], esp
        W32(c.eax, c.esi);  // 004D5DE1 mov [eax], esi
        CallAt(c, 0x0011E570, 0x004D5DE8);  // 004D5DE3 call 0x0011E570
        c.eax = R32(0x921D6Cu);  // 004D5DE8 mov eax, [0x00921D6C]
        c.ecx = R32(c.eax + 0x8FCu);  // 004D5DED mov ecx, [eax+0x8FC]
        c.esp = c.esp + 0x8u;  // 004D5DF3 add esp, 0x08
        if (c.ecx != 0) goto loc_004D5F49;  // 004D5DF8 jnz 0x004D5F49
        LoadSS(c, 0, R32(0x83EC9Cu));  // 004D5DFE movss xmm0, dword ptr [0x0083EC9C]
        c.ecx = c.esp + 0x38u;  // 004D5E06 lea ecx, [esp+0x38]
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 004D5E0A movss [esp+0x38], xmm0
        Push(c, c.ecx);  // 004D5E10 push ecx
        goto loc_004D5F2B;  // 004D5E11 jmp 0x004D5F2B
    }
    c.edx = c.esp + 0x40u;  // 004D5E16 lea edx, [esp+0x40]
    Push(c, c.edx);  // 004D5E1A push edx
    c.ecx = c.esp + 0x10u;  // 004D5E1B lea ecx, [esp+0x10]
    CallAt(c, 0x00119C90, 0x004D5E24);  // 004D5E1F call 0x00119C90
    Push(c, 0x7FF0C4u);  // 004D5E24 push 0x7FF0C4
    Push(c, c.eax);  // 004D5E29 push eax
    W32(c.esp + 0xA4u, 0x12u);  // 004D5E2A mov dword ptr [esp+0xA4], 0x12
    CallAt(c, 0x0011D7C0, 0x004D5E3A);  // 004D5E35 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004D5E3A add esp, 0x08
    c.ecx = c.esp + 0x40u;  // 004D5E3D lea ecx, [esp+0x40]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004D5E41 mov bl, al
    W32(c.esp + 0x9Cu, c.edi);  // 004D5E43 mov [esp+0x9C], edi
    CallAt(c, 0x0011D640, 0x004D5E4F);  // 004D5E4A call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 004D5E51 jz 0x004D5EA5
        c.eax = c.esp + 0xCu;  // 004D5E53 lea eax, [esp+0x0C]
        Push(c, c.eax);  // 004D5E57 push eax
        Push(c, c.esi);  // 004D5E58 push esi
        CallAt(c, R32(0x922888u), 0x004D5E5F);  // 004D5E59 call [0x00922888]
        c.esp = c.esp + 0x8u;  // 004D5E5F add esp, 0x08
        c.eax = 0x1EAC1477u;  // 004D5E62 mov eax, 0x1EAC1477
        Push(c, c.eax);  // 004D5E67 push eax
        Push(c, c.ecx);  // 004D5E68 push ecx
        c.eax = c.esp;  // 004D5E69 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 004D5E6B mov [esp+0x18], esp
        W32(c.eax, c.esi);  // 004D5E6F mov [eax], esi
        CallAt(c, 0x0011E570, 0x004D5E76);  // 004D5E71 call 0x0011E570
        c.ecx = R32(0x921D6Cu);  // 004D5E76 mov ecx, [0x00921D6C]
        c.eax = R32(c.ecx + 0x868u);  // 004D5E7C mov eax, [ecx+0x868]
        c.esp = c.esp + 0x8u;  // 004D5E82 add esp, 0x08
        if (c.eax != 0) goto loc_004D5F49;  // 004D5E87 jnz 0x004D5F49
        LoadSS(c, 0, R32(0x83EC9Cu));  // 004D5E8D movss xmm0, dword ptr [0x0083EC9C]
        c.edx = c.esp + 0x48u;  // 004D5E95 lea edx, [esp+0x48]
        W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 004D5E99 movss [esp+0x48], xmm0
        Push(c, c.edx);  // 004D5E9F push edx
        goto loc_004D5F2B;  // 004D5EA0 jmp 0x004D5F2B
    }
    c.eax = c.esp + 0x1Cu;  // 004D5EA5 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004D5EA9 push eax
    c.ecx = c.esp + 0x10u;  // 004D5EAA lea ecx, [esp+0x10]
    CallAt(c, 0x00119C90, 0x004D5EB3);  // 004D5EAE call 0x00119C90
    Push(c, 0x7FF0B8u);  // 004D5EB3 push 0x7FF0B8
    Push(c, c.eax);  // 004D5EB8 push eax
    W32(c.esp + 0xA4u, 0x13u);  // 004D5EB9 mov dword ptr [esp+0xA4], 0x13
    CallAt(c, 0x0011D7C0, 0x004D5EC9);  // 004D5EC4 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004D5EC9 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 004D5ECC lea ecx, [esp+0x1C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004D5ED0 mov bl, al
    W32(c.esp + 0x9Cu, c.edi);  // 004D5ED2 mov [esp+0x9C], edi
    CallAt(c, 0x0011D640, 0x004D5EDE);  // 004D5ED9 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_004D5F49;  // 004D5EE0 jz 0x004D5F49
    c.ecx = c.esp + 0xCu;  // 004D5EE2 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 004D5EE6 push ecx
    Push(c, c.esi);  // 004D5EE7 push esi
    CallAt(c, R32(0x922888u), 0x004D5EEE);  // 004D5EE8 call [0x00922888]
    c.esp = c.esp + 0x8u;  // 004D5EEE add esp, 0x08
    c.eax = 0x1EAC1477u;  // 004D5EF1 mov eax, 0x1EAC1477
    Push(c, c.eax);  // 004D5EF6 push eax
    Push(c, c.ecx);  // 004D5EF7 push ecx
    c.eax = c.esp;  // 004D5EF8 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004D5EFA mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 004D5EFE mov [eax], esi
    CallAt(c, 0x0011E570, 0x004D5F05);  // 004D5F00 call 0x0011E570
    c.edx = R32(0x921D6Cu);  // 004D5F05 mov edx, [0x00921D6C]
    c.eax = R32(c.edx + 0x8F8u);  // 004D5F0B mov eax, [edx+0x8F8]
    c.esp = c.esp + 0x8u;  // 004D5F11 add esp, 0x08
    if (c.eax != 0) goto loc_004D5F49;  // 004D5F16 jnz 0x004D5F49
    LoadSS(c, 0, R32(0x83EC9Cu));  // 004D5F18 movss xmm0, dword ptr [0x0083EC9C]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 004D5F20 movss [esp+0x18], xmm0
    c.eax = c.esp + 0x18u;  // 004D5F26 lea eax, [esp+0x18]
loc_004D5F2A:
    Push(c, c.eax);  // 004D5F2A push eax
loc_004D5F2B:
    Push(c, c.ecx);  // 004D5F2B push ecx
    c.eax = c.esp;  // 004D5F2C mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004D5F2E mov [esp+0x18], esp
    Push(c, 0x4BECD0u);  // 004D5F32 push 0x4BECD0
    Push(c, 0x0u);  // 004D5F37 push 0x00
    Push(c, 0x0u);  // 004D5F39 push 0x00
    Push(c, 0x0u);  // 004D5F3B push 0x00
    Push(c, 0x0u);  // 004D5F3D push 0x00
    W32(c.eax, c.esi);  // 004D5F3F mov [eax], esi
    CallAt(c, 0x0045A920, 0x004D5F46);  // 004D5F41 call 0x0045A920
loc_004D5F46:
    c.esp = c.esp + 0x1Cu;  // 004D5F46 add esp, 0x1C
loc_004D5F49:
    c.ecx = R32(c.esp + 0xCu);  // 004D5F49 mov ecx, [esp+0x0C]
    Push(c, c.ecx);  // 004D5F4D push ecx
    Push(c, c.ecx);  // 004D5F4E push ecx
    c.eax = c.esp;  // 004D5F4F mov eax, esp
    c.edx = c.esp + 0x98u;  // 004D5F51 lea edx, [esp+0x98]
    W32(c.esp + 0x18u, c.esp);  // 004D5F58 mov [esp+0x18], esp
    Push(c, c.edx);  // 004D5F5C push edx
    W32(c.eax, c.esi);  // 004D5F5D mov [eax], esi
    CallAt(c, 0x004B7240, 0x004D5F64);  // 004D5F5F call 0x004B7240
    c.eax = R32(c.eax);  // 004D5F64 mov eax, [eax]
    c.esp = c.esp + 0xCu;  // 004D5F66 add esp, 0x0C
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0xCu, c.eax);  // 004D5F6B mov [esp+0x0C], eax
    if (ua != ub) goto loc_004D5310;  // 004D5F6F jnz 0x004D5310
    c.ecx = R32(c.esp + 0x94u);  // 004D5F75 mov ecx, [esp+0x94]
    c.edi = Pop(c);  // 004D5F7C pop edi
    c.esi = Pop(c);  // 004D5F7D pop esi
    W32(c.fs_base, c.ecx);  // 004D5F7E mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004D5F85 pop ebx
    c.esp = c.esp + 0x94u;  // 004D5F86 add esp, 0x94
    return Ret(c);  // 004D5F8C ret
loc_004D5F8D:
    c.eax = c.esp + 0xCu;  // 004D5F8D lea eax, [esp+0x0C]
    Push(c, c.eax);  // 004D5F91 push eax
    Push(c, c.esi);  // 004D5F92 push esi
    CallAt(c, R32(0x922888u), 0x004D5F99);  // 004D5F93 call [0x00922888]
    c.esp = c.esp + 0x8u;  // 004D5F99 add esp, 0x08
    c.eax = 0x1EAC1477u;  // 004D5F9C mov eax, 0x1EAC1477
    Push(c, c.eax);  // 004D5FA1 push eax
    Push(c, c.ecx);  // 004D5FA2 push ecx
    c.eax = c.esp;  // 004D5FA3 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004D5FA5 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 004D5FA9 mov [eax], esi
    CallAt(c, 0x0011E570, 0x004D5FB0);  // 004D5FAB call 0x0011E570
    c.ecx = R32(c.esp + 0x14u);  // 004D5FB0 mov ecx, [esp+0x14]
    Push(c, 0xE1453A61u);  // 004D5FB4 push 0xE1453A61
    Push(c, c.ecx);  // 004D5FB9 push ecx
    c.edx = c.esp + 0x24u;  // 004D5FBA lea edx, [esp+0x24]
    Push(c, c.edx);  // 004D5FBE push edx
    CallAt(c, R32(0x922990u), 0x004D5FC5);  // 004D5FBF call [0x00922990]
    c.ecx = R32(c.esp + 0x20u);  // 004D5FC5 mov ecx, [esp+0x20]
    c.eax = R32(c.eax);  // 004D5FC9 mov eax, [eax]
    Push(c, 0xE087BE85u);  // 004D5FCB push 0xE087BE85
    Push(c, c.ecx);  // 004D5FD0 push ecx
    c.edx = c.esp + 0x3Cu;  // 004D5FD1 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 004D5FD5 push edx
    W32(c.esp + 0x38u, c.eax);  // 004D5FD6 mov [esp+0x38], eax
    CallAt(c, R32(0x922990u), 0x004D5FE0);  // 004D5FDA call [0x00922990]
    c.eax = R32(c.eax);  // 004D5FE0 mov eax, [eax]
    c.ecx = c.esp + 0x38u;  // 004D5FE2 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 004D5FE6 push ecx
    c.edx = c.esp + 0x40u;  // 004D5FE7 lea edx, [esp+0x40]
    Push(c, c.edx);  // 004D5FEB push edx
    Push(c, c.esi);  // 004D5FEC push esi
    W32(c.esp + 0x48u, c.eax);  // 004D5FED mov [esp+0x48], eax
    CallAt(c, R32(0x922884u), 0x004D5FF7);  // 004D5FF1 call [0x00922884]
    c.eax = R32(c.esp + 0x38u);  // 004D5FF7 mov eax, [esp+0x38]
    Push(c, 0xE1453A61u);  // 004D5FFB push 0xE1453A61
    Push(c, c.eax);  // 004D6000 push eax
    c.ecx = c.esp + 0x48u;  // 004D6001 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 004D6005 push ecx
    CallAt(c, R32(0x922990u), 0x004D600C);  // 004D6006 call [0x00922990]
    c.edx = R32(c.eax);  // 004D600C mov edx, [eax]
    c.esp = c.esp + 0x38u;  // 004D600E add esp, 0x38
    c.eax = c.esp + 0x18u;  // 004D6011 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004D6015 push eax
    Push(c, c.ecx);  // 004D6016 push ecx
    W32(c.esp + 0x28u, c.esp);  // 004D6017 mov [esp+0x28], esp
    c.eax = c.esp;  // 004D601B mov eax, esp
    W32(c.esp + 0x20u, c.edx);  // 004D601D mov [esp+0x20], edx
    Push(c, 0x4D61B0u);  // 004D6021 push 0x4D61B0
    goto loc_004D5565;  // 004D6026 jmp 0x004D5565
loc_004D602B:
    c.eax = c.esp + 0xCu;  // 004D602B lea eax, [esp+0x0C]
    Push(c, c.eax);  // 004D602F push eax
    goto loc_004D5559;  // 004D6030 jmp 0x004D5559
}

// BroLvl_tunisia_WaitTillLoop_4DED64 (004DED64): a piece of FUN_004decb0 (+0xB4); the texts tag_driver; calls ScriptString_Equals, ScrHandle_GetString2C40, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, ScriptString_Release, Scr_WaitTill, ScrField_Default_59CB9DD1, Scr_Wait; the script interface's 0x922B38, 0x922620, 0x92261C, 0x9224C0; a loop; no return of its own (runs on or jumps on)
void BroLvl_tunisia_WaitTillLoop_4DED64(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    goto loc_004DED70;  // 004DED64 jmp 0x004DED70
loc_004DED70:
    c.ecx = c.esp + 0x324u;  // 004DED70 lea ecx, [esp+0x324]
    Push(c, 0x7F5C28u);  // 004DED77 push 0x7F5C28
    Push(c, c.ecx);  // 004DED7C push ecx
    CallAt(c, 0x0011D7C0, 0x004DED82);  // 004DED7D call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004DED82 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_004DFEB4;  // 004DED87 jz 0x004DFEB4
    Push(c, c.esi);  // 004DED8D push esi
    CallAt(c, R32(0x922B38u), 0x004DED94);  // 004DED8E call [0x00922B38]
    x87_push(c, double(F(0x83EB94u)));  // 004DED94 fld [0x0083EB94]
    c.esp = c.esp + 0x4u;  // 004DED9A add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 004DED9D fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 004DED9F fstp st0
    if (da > db) {  // 004DEDA1 jbe 0x004DEDAA
        c.eax = 0x1u;  // 004DEDA3 mov eax, 0x01
        goto loc_004DEDAC;  // 004DEDA8 jmp 0x004DEDAC
    }
    c.eax = 0u;  // 004DEDAA xor eax, eax
loc_004DEDAC:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004DEDAC cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 004DEDB7 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004DF110;  // 004DEDBB jnp 0x004DF110
loc_004DEDC1:
    Push(c, c.esi);  // 004DEDC1 push esi
    CallAt(c, R32(0x922B38u), 0x004DEDC8);  // 004DEDC2 call [0x00922B38]
    x87_push(c, double(F(0x83EB94u)));  // 004DEDC8 fld [0x0083EB94]
    c.esp = c.esp + 0x4u;  // 004DEDCE add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 004DEDD1 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 004DEDD3 fstp st0
    if (da > db) {  // 004DEDD5 jbe 0x004DEDDE
        c.eax = 0x1u;  // 004DEDD7 mov eax, 0x01
        goto loc_004DEDE0;  // 004DEDDC jmp 0x004DEDE0
    }
    c.eax = 0u;  // 004DEDDE xor eax, eax
loc_004DEDE0:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004DEDE0 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 004DEDEB lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.ecx = c.esp + 0x320u;  // 004DEDEF lea ecx, [esp+0x320]
    if (EvenParity(ua & ub)) {  // 004DEDF6 jnp 0x004DEFA0
        c.edx = c.esp + 0x140u;  // 004DEDFC lea edx, [esp+0x140]
        Push(c, c.edx);  // 004DEE03 push edx
        CallAt(c, 0x0011A170, 0x004DEE09);  // 004DEE04 call 0x0011A170
        Push(c, c.eax);  // 004DEE09 push eax
        c.eax = c.esp + 0x298u;  // 004DEE0A lea eax, [esp+0x298]
        Push(c, c.eax);  // 004DEE11 push eax
        W8(c.esp + 0x31Cu, uint8_t(0x1u));  // 004DEE12 mov byte ptr [esp+0x31C], 0x01
        W32(c.esp + 0x18u, 0x3453EC23u);  // 004DEE1A mov dword ptr [esp+0x18], 0x3453EC23
        CallAt(c, 0x0011D8B0, 0x004DEE27);  // 004DEE22 call 0x0011D8B0
        c.ecx = R32(0x921D6Cu);  // 004DEE27 mov ecx, [0x00921D6C]
        c.esp = c.esp + 0x8u;  // 004DEE2D add esp, 0x08
        Push(c, c.eax);  // 004DEE30 push eax
        c.ecx = c.ecx + 0x19Cu;  // 004DEE31 add ecx, 0x19C
        CallAt(c, 0x004641E0, 0x004DEE3C);  // 004DEE37 call 0x004641E0
        c.ecx = c.esp + 0x10u;  // 004DEE3C lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 004DEE40 push ecx
        c.ebp = c.eax;  // 004DEE41 mov ebp, eax
        c.edx = c.esp + 0x38u;  // 004DEE43 lea edx, [esp+0x38]
        Push(c, c.edx);  // 004DEE47 push edx
        c.ecx = c.ebp;  // 004DEE48 mov ecx, ebp
        CallAt(c, 0x0045E6D0, 0x004DEE4F);  // 004DEE4A call 0x0045E6D0
        c.ecx = R32(c.ebp + 0x8u);  // 004DEE4F mov ecx, [ebp+0x08]
        c.eax = R32(c.esp + 0x34u);  // 004DEE52 mov eax, [esp+0x34]
        if (c.eax == c.ecx) {  // 004DEE58 jnz 0x004DEE89
            c.eax = c.esp + 0x184u;  // 004DEE5A lea eax, [esp+0x184]
            Push(c, c.eax);  // 004DEE61 push eax
            c.ecx = c.esp + 0x308u;  // 004DEE62 lea ecx, [esp+0x308]
            Push(c, c.ecx);  // 004DEE69 push ecx
            c.ecx = c.ebp;  // 004DEE6A mov ecx, ebp
            W32(c.esp + 0x18Cu, 0x3453EC23u);  // 004DEE6C mov dword ptr [esp+0x18C], 0x3453EC23
            W32(c.esp + 0x190u, c.ebx);  // 004DEE77 mov [esp+0x190], ebx
            CallAt(c, 0x004608A0, 0x004DEE83);  // 004DEE7E call 0x004608A0
            c.eax = R32(c.eax);  // 004DEE83 mov eax, [eax]
            W32(c.esp + 0x34u, c.eax);  // 004DEE85 mov [esp+0x34], eax
        }
        c.ebp = R32(c.eax + 0xCu);  // 004DEE89 mov ebp, [eax+0x0C]
        LoadSS(c, 0, R32(0x922EB8u));  // 004DEE8C movss xmm0, dword ptr [0x00922EB8]
        c.edx = c.esp + 0x324u;  // 004DEE94 lea edx, [esp+0x324]
        Push(c, c.edx);  // 004DEE9B push edx
        c.eax = c.esp + 0x118u;  // 004DEE9C lea eax, [esp+0x118]
        Push(c, c.eax);  // 004DEEA3 push eax
        Push(c, c.esi);  // 004DEEA4 push esi
        W32(c.esp + 0x120u, c.xmm[0].u[0]);  // 004DEEA5 movss [esp+0x120], xmm0
        W32(c.esp + 0x124u, c.xmm[0].u[0]);  // 004DEEAE movss [esp+0x124], xmm0
        W32(c.esp + 0x128u, c.xmm[0].u[0]);  // 004DEEB7 movss [esp+0x128], xmm0
        CallAt(c, R32(0x922620u), 0x004DEEC6);  // 004DEEC0 call [0x00922620]
        c.ecx = R32(c.esp + 0x120u);  // 004DEEC6 mov ecx, [esp+0x120]
        c.edx = R32(c.esp + 0x124u);  // 004DEECD mov edx, [esp+0x124]
        LoadSS(c, 0, R32(0x922EB8u));  // 004DEED4 movss xmm0, dword ptr [0x00922EB8]
        c.eax = R32(c.esp + 0x128u);  // 004DEEDC mov eax, [esp+0x128]
        W32(c.esp + 0x288u, c.ecx);  // 004DEEE3 mov [esp+0x288], ecx
        c.ecx = c.esp + 0x330u;  // 004DEEEA lea ecx, [esp+0x330]
        W32(c.esp + 0x28Cu, c.edx);  // 004DEEF1 mov [esp+0x28C], edx
        Push(c, c.ecx);  // 004DEEF8 push ecx
        c.edx = c.esp + 0x7Cu;  // 004DEEF9 lea edx, [esp+0x7C]
        Push(c, c.edx);  // 004DEEFD push edx
        Push(c, c.esi);  // 004DEEFE push esi
        W32(c.esp + 0x29Cu, c.eax);  // 004DEEFF mov [esp+0x29C], eax
        W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 004DEF06 movss [esp+0x84], xmm0
        W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 004DEF0F movss [esp+0x88], xmm0
        W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 004DEF18 movss [esp+0x8C], xmm0
        CallAt(c, R32(0x92261Cu), 0x004DEF27);  // 004DEF21 call [0x0092261C]
        c.eax = R32(c.esp + 0x84u);  // 004DEF27 mov eax, [esp+0x84]
        c.ecx = R32(c.esp + 0x88u);  // 004DEF2E mov ecx, [esp+0x88]
        c.edx = R32(c.esp + 0x8Cu);  // 004DEF35 mov edx, [esp+0x8C]
        Push(c, c.ebp);  // 004DEF3C push ebp
        W32(c.esp + 0x1F0u, c.eax);  // 004DEF3D mov [esp+0x1F0], eax
        c.eax = c.esp + 0x298u;  // 004DEF44 lea eax, [esp+0x298]
        Push(c, c.eax);  // 004DEF4B push eax
        W32(c.esp + 0x1F8u, c.ecx);  // 004DEF4C mov [esp+0x1F8], ecx
        c.ecx = c.esp + 0x1F4u;  // 004DEF53 lea ecx, [esp+0x1F4]
        Push(c, c.ecx);  // 004DEF5A push ecx
        Push(c, 0x54E3B2B6u);  // 004DEF5B push 0x54E3B2B6
        Push(c, c.edi);  // 004DEF60 push edi
        W32(c.esp + 0x208u, c.edx);  // 004DEF61 mov [esp+0x208], edx
        CallAt(c, R32(0x9224C0u), 0x004DEF6E);  // 004DEF68 call [0x009224C0]
        c.esp = c.esp + 0x2Cu;  // 004DEF6E add esp, 0x2C
        c.ecx = c.esp + 0x140u;  // 004DEF71 lea ecx, [esp+0x140]
        W8(c.esp + 0x314u, uint8_t((c.ebx & 0xFF)));  // 004DEF78 mov byte ptr [esp+0x314], bl
        CallAt(c, 0x0011D640, 0x004DEF84);  // 004DEF7F call 0x0011D640
        c.eax = 0x54E3B2B6u;  // 004DEF84 mov eax, 0x54E3B2B6
        Push(c, c.eax);  // 004DEF89 push eax
        Push(c, c.ecx);  // 004DEF8A push ecx
        c.eax = c.esp;  // 004DEF8B mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 004DEF8D mov [esp+0x18], esp
        W32(c.eax, c.edi);  // 004DEF91 mov [eax], edi
        CallAt(c, 0x0011E570, 0x004DEF98);  // 004DEF93 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 004DEF98 add esp, 0x08
        goto loc_004DEDC1;  // 004DEF9B jmp 0x004DEDC1
    }
    c.edx = c.esp + 0x148u;  // 004DEFA0 lea edx, [esp+0x148]
    Push(c, c.edx);  // 004DEFA7 push edx
    CallAt(c, 0x0011A170, 0x004DEFAD);  // 004DEFA8 call 0x0011A170
    Push(c, c.eax);  // 004DEFAD push eax
    c.eax = c.esp + 0x2B4u;  // 004DEFAE lea eax, [esp+0x2B4]
    Push(c, c.eax);  // 004DEFB5 push eax
    W8(c.esp + 0x31Cu, uint8_t(0x2u));  // 004DEFB6 mov byte ptr [esp+0x31C], 0x02
    W32(c.esp + 0x18u, 0x8BD5B2F2u);  // 004DEFBE mov dword ptr [esp+0x18], 0x8BD5B2F2
    CallAt(c, 0x0011D8B0, 0x004DEFCB);  // 004DEFC6 call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004DEFCB mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004DEFD1 add esp, 0x08
    Push(c, c.eax);  // 004DEFD4 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004DEFD5 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004DEFE0);  // 004DEFDB call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004DEFE0 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004DEFE4 push ecx
    c.ebp = c.eax;  // 004DEFE5 mov ebp, eax
    c.edx = c.esp + 0x3Cu;  // 004DEFE7 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 004DEFEB push edx
    c.ecx = c.ebp;  // 004DEFEC mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004DEFF3);  // 004DEFEE call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004DEFF3 mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x38u);  // 004DEFF6 mov eax, [esp+0x38]
    if (c.eax == c.ecx) {  // 004DEFFC jnz 0x004DF02D
        c.eax = c.esp + 0x174u;  // 004DEFFE lea eax, [esp+0x174]
        Push(c, c.eax);  // 004DF005 push eax
        c.ecx = c.esp + 0x2D8u;  // 004DF006 lea ecx, [esp+0x2D8]
        Push(c, c.ecx);  // 004DF00D push ecx
        c.ecx = c.ebp;  // 004DF00E mov ecx, ebp
        W32(c.esp + 0x17Cu, 0x8BD5B2F2u);  // 004DF010 mov dword ptr [esp+0x17C], 0x8BD5B2F2
        W32(c.esp + 0x180u, c.ebx);  // 004DF01B mov [esp+0x180], ebx
        CallAt(c, 0x004608A0, 0x004DF027);  // 004DF022 call 0x004608A0
        c.eax = R32(c.eax);  // 004DF027 mov eax, [eax]
        W32(c.esp + 0x38u, c.eax);  // 004DF029 mov [esp+0x38], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004DF02D mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DF030 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004DF038 lea edx, [esp+0x324]
    Push(c, c.edx);  // 004DF03F push edx
    c.eax = c.esp + 0x40u;  // 004DF040 lea eax, [esp+0x40]
    Push(c, c.eax);  // 004DF044 push eax
    Push(c, c.esi);  // 004DF045 push esi
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 004DF046 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 004DF04C movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 004DF052 movss [esp+0x50], xmm0
    CallAt(c, R32(0x922620u), 0x004DF05E);  // 004DF058 call [0x00922620]
    c.ecx = R32(c.esp + 0x48u);  // 004DF05E mov ecx, [esp+0x48]
    c.edx = R32(c.esp + 0x4Cu);  // 004DF062 mov edx, [esp+0x4C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DF066 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x50u);  // 004DF06E mov eax, [esp+0x50]
    W32(c.esp + 0x240u, c.ecx);  // 004DF072 mov [esp+0x240], ecx
    c.ecx = c.esp + 0x330u;  // 004DF079 lea ecx, [esp+0x330]
    W32(c.esp + 0x244u, c.edx);  // 004DF080 mov [esp+0x244], edx
    Push(c, c.ecx);  // 004DF087 push ecx
    c.edx = c.esp + 0x94u;  // 004DF088 lea edx, [esp+0x94]
    Push(c, c.edx);  // 004DF08F push edx
    Push(c, c.esi);  // 004DF090 push esi
    W32(c.esp + 0x254u, c.eax);  // 004DF091 mov [esp+0x254], eax
    W32(c.esp + 0x9Cu, c.xmm[0].u[0]);  // 004DF098 movss [esp+0x9C], xmm0
    W32(c.esp + 0xA0u, c.xmm[0].u[0]);  // 004DF0A1 movss [esp+0xA0], xmm0
    W32(c.esp + 0xA4u, c.xmm[0].u[0]);  // 004DF0AA movss [esp+0xA4], xmm0
    CallAt(c, R32(0x92261Cu), 0x004DF0B9);  // 004DF0B3 call [0x0092261C]
    c.eax = R32(c.esp + 0x9Cu);  // 004DF0B9 mov eax, [esp+0x9C]
    c.ecx = R32(c.esp + 0xA0u);  // 004DF0C0 mov ecx, [esp+0xA0]
    c.edx = R32(c.esp + 0xA4u);  // 004DF0C7 mov edx, [esp+0xA4]
    Push(c, c.ebp);  // 004DF0CE push ebp
    W32(c.esp + 0x1C0u, c.eax);  // 004DF0CF mov [esp+0x1C0], eax
    c.eax = c.esp + 0x250u;  // 004DF0D6 lea eax, [esp+0x250]
    Push(c, c.eax);  // 004DF0DD push eax
    W32(c.esp + 0x1C8u, c.ecx);  // 004DF0DE mov [esp+0x1C8], ecx
    c.ecx = c.esp + 0x1C4u;  // 004DF0E5 lea ecx, [esp+0x1C4]
    Push(c, c.ecx);  // 004DF0EC push ecx
    Push(c, 0x54E3B2B6u);  // 004DF0ED push 0x54E3B2B6
    Push(c, c.edi);  // 004DF0F2 push edi
    W32(c.esp + 0x1D8u, c.edx);  // 004DF0F3 mov [esp+0x1D8], edx
    CallAt(c, R32(0x9224C0u), 0x004DF100);  // 004DF0FA call [0x009224C0]
    c.ecx = c.esp + 0x174u;  // 004DF100 lea ecx, [esp+0x174]
    goto loc_004DFE8E;  // 004DF107 jmp 0x004DFE8E
loc_004DF110:
    Push(c, c.esi);  // 004DF110 push esi
    CallAt(c, R32(0x922B38u), 0x004DF117);  // 004DF111 call [0x00922B38]
    x87_push(c, double(F(0x83EB94u)));  // 004DF117 fld [0x0083EB94]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 004DF11D fxch st1
    c.esp = c.esp + 0x4u;  // 004DF11F add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 004DF122 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 004DF124 fstp st0
    if (da > db) {  // 004DF126 jbe 0x004DF12F
        c.eax = 0x1u;  // 004DF128 mov eax, 0x01
        goto loc_004DF131;  // 004DF12D jmp 0x004DF131
    }
    c.eax = 0u;  // 004DF12F xor eax, eax
loc_004DF131:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004DF131 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 004DF13C lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004DFD20;  // 004DF140 jnp 0x004DFD20
    Push(c, c.ecx);  // 004DF146 push ecx
    c.eax = c.esp;  // 004DF147 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004DF149 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 004DF14D mov [eax], esi
    CallAt(c, 0x00129400, 0x004DF154);  // 004DF14F call 0x00129400
    c.ecx = R32(c.eax);  // 004DF154 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 004DF156 add esp, 0x04
    if (c.ecx != 0x7151174u) goto loc_004DF64F;  // 004DF15F jnz 0x004DF64F
    c.edx = c.esp + 0x150u;  // 004DF165 lea edx, [esp+0x150]
    Push(c, c.edx);  // 004DF16C push edx
    c.ecx = c.esp + 0x324u;  // 004DF16D lea ecx, [esp+0x324]
    CallAt(c, 0x0011A170, 0x004DF179);  // 004DF174 call 0x0011A170
    Push(c, c.eax);  // 004DF179 push eax
    c.eax = c.esp + 0x2A4u;  // 004DF17A lea eax, [esp+0x2A4]
    Push(c, c.eax);  // 004DF181 push eax
    W8(c.esp + 0x31Cu, uint8_t(0x3u));  // 004DF182 mov byte ptr [esp+0x31C], 0x03
    W32(c.esp + 0x18u, 0x95F5DF60u);  // 004DF18A mov dword ptr [esp+0x18], 0x95F5DF60
    CallAt(c, 0x0011D8B0, 0x004DF197);  // 004DF192 call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004DF197 mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004DF19D add esp, 0x08
    Push(c, c.eax);  // 004DF1A0 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004DF1A1 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004DF1AC);  // 004DF1A7 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004DF1AC lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004DF1B0 push ecx
    c.ebp = c.eax;  // 004DF1B1 mov ebp, eax
    c.edx = c.esp + 0x20u;  // 004DF1B3 lea edx, [esp+0x20]
    Push(c, c.edx);  // 004DF1B7 push edx
    c.ecx = c.ebp;  // 004DF1B8 mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004DF1BF);  // 004DF1BA call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004DF1BF mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x1Cu);  // 004DF1C2 mov eax, [esp+0x1C]
    if (c.eax == c.ecx) {  // 004DF1C8 jnz 0x004DF1F9
        c.eax = c.esp + 0x194u;  // 004DF1CA lea eax, [esp+0x194]
        Push(c, c.eax);  // 004DF1D1 push eax
        c.ecx = c.esp + 0x2E8u;  // 004DF1D2 lea ecx, [esp+0x2E8]
        Push(c, c.ecx);  // 004DF1D9 push ecx
        c.ecx = c.ebp;  // 004DF1DA mov ecx, ebp
        W32(c.esp + 0x19Cu, 0x95F5DF60u);  // 004DF1DC mov dword ptr [esp+0x19C], 0x95F5DF60
        W32(c.esp + 0x1A0u, c.ebx);  // 004DF1E7 mov [esp+0x1A0], ebx
        CallAt(c, 0x004608A0, 0x004DF1F3);  // 004DF1EE call 0x004608A0
        c.eax = R32(c.eax);  // 004DF1F3 mov eax, [eax]
        W32(c.esp + 0x1Cu, c.eax);  // 004DF1F5 mov [esp+0x1C], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004DF1F9 mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DF1FC movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004DF204 lea edx, [esp+0x324]
    Push(c, c.edx);  // 004DF20B push edx
    c.eax = c.esp + 0x100u;  // 004DF20C lea eax, [esp+0x100]
    Push(c, c.eax);  // 004DF213 push eax
    Push(c, c.esi);  // 004DF214 push esi
    W32(c.esp + 0x108u, c.xmm[0].u[0]);  // 004DF215 movss [esp+0x108], xmm0
    W32(c.esp + 0x10Cu, c.xmm[0].u[0]);  // 004DF21E movss [esp+0x10C], xmm0
    W32(c.esp + 0x110u, c.xmm[0].u[0]);  // 004DF227 movss [esp+0x110], xmm0
    CallAt(c, R32(0x922620u), 0x004DF236);  // 004DF230 call [0x00922620]
    c.ecx = R32(c.esp + 0x108u);  // 004DF236 mov ecx, [esp+0x108]
    c.edx = R32(c.esp + 0x10Cu);  // 004DF23D mov edx, [esp+0x10C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DF244 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x110u);  // 004DF24C mov eax, [esp+0x110]
    W32(c.esp + 0x270u, c.ecx);  // 004DF253 mov [esp+0x270], ecx
    c.ecx = c.esp + 0x330u;  // 004DF25A lea ecx, [esp+0x330]
    W32(c.esp + 0x274u, c.edx);  // 004DF261 mov [esp+0x274], edx
    Push(c, c.ecx);  // 004DF268 push ecx
    c.edx = c.esp + 0xACu;  // 004DF269 lea edx, [esp+0xAC]
    Push(c, c.edx);  // 004DF270 push edx
    Push(c, c.esi);  // 004DF271 push esi
    W32(c.esp + 0x284u, c.eax);  // 004DF272 mov [esp+0x284], eax
    W32(c.esp + 0xB4u, c.xmm[0].u[0]);  // 004DF279 movss [esp+0xB4], xmm0
    W32(c.esp + 0xB8u, c.xmm[0].u[0]);  // 004DF282 movss [esp+0xB8], xmm0
    W32(c.esp + 0xBCu, c.xmm[0].u[0]);  // 004DF28B movss [esp+0xBC], xmm0
    CallAt(c, R32(0x92261Cu), 0x004DF29A);  // 004DF294 call [0x0092261C]
    c.eax = R32(c.esp + 0xB4u);  // 004DF29A mov eax, [esp+0xB4]
    c.ecx = R32(c.esp + 0xB8u);  // 004DF2A1 mov ecx, [esp+0xB8]
    c.edx = R32(c.esp + 0xBCu);  // 004DF2A8 mov edx, [esp+0xBC]
    Push(c, c.ebp);  // 004DF2AF push ebp
    W32(c.esp + 0x220u, c.eax);  // 004DF2B0 mov [esp+0x220], eax
    c.eax = c.esp + 0x280u;  // 004DF2B7 lea eax, [esp+0x280]
    Push(c, c.eax);  // 004DF2BE push eax
    W32(c.esp + 0x228u, c.ecx);  // 004DF2BF mov [esp+0x228], ecx
    c.ecx = c.esp + 0x224u;  // 004DF2C6 lea ecx, [esp+0x224]
    Push(c, c.ecx);  // 004DF2CD push ecx
    Push(c, 0x54E3B2B6u);  // 004DF2CE push 0x54E3B2B6
    Push(c, c.edi);  // 004DF2D3 push edi
    W32(c.esp + 0x238u, c.edx);  // 004DF2D4 mov [esp+0x238], edx
    CallAt(c, R32(0x9224C0u), 0x004DF2E1);  // 004DF2DB call [0x009224C0]
    c.ecx = c.esp + 0x17Cu;  // 004DF2E1 lea ecx, [esp+0x17C]
loc_004DF2E8:
    c.esp = c.esp + 0x2Cu;  // 004DF2E8 add esp, 0x2C
    W8(c.esp + 0x314u, uint8_t((c.ebx & 0xFF)));  // 004DF2EB mov byte ptr [esp+0x314], bl
    CallAt(c, 0x0011D640, 0x004DF2F7);  // 004DF2F2 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 004DF2F7 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 004DF2FC push eax
    Push(c, c.ecx);  // 004DF2FD push ecx
    c.eax = c.esp;  // 004DF2FE mov eax, esp
    W32(c.eax, c.edi);  // 004DF300 mov [eax], edi
    W32(c.esp + 0x18u, c.esp);  // 004DF302 mov [esp+0x18], esp
    CallAt(c, 0x0011E570, 0x004DF30B);  // 004DF306 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004DF30B add esp, 0x08
    Push(c, c.ecx);  // 004DF30E push ecx
    c.eax = c.esp;  // 004DF30F mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004DF311 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 004DF315 mov [eax], esi
    CallAt(c, 0x00129400, 0x004DF31C);  // 004DF317 call 0x00129400
    c.ecx = R32(c.eax);  // 004DF31C mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 004DF31E add esp, 0x04
    if (c.ecx != 0x7151174u) goto loc_004DF4EB;  // 004DF327 jnz 0x004DF4EB
    Push(c, c.esi);  // 004DF32D push esi
    CallAt(c, R32(0x922B38u), 0x004DF334);  // 004DF32E call [0x00922B38]
    x87_push(c, double(F(0x83EB94u)));  // 004DF334 fld [0x0083EB94]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 004DF33A fxch st1
    c.esp = c.esp + 0x4u;  // 004DF33C add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 004DF33F fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 004DF341 fstp st0
    if (da > db) {  // 004DF343 jbe 0x004DF34C
        c.eax = 0x1u;  // 004DF345 mov eax, 0x01
        goto loc_004DF34E;  // 004DF34A jmp 0x004DF34E
    }
    c.eax = 0u;  // 004DF34C xor eax, eax
loc_004DF34E:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004DF34E cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 004DF359 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004DF4EB;  // 004DF35D jnp 0x004DF4EB
    c.edx = c.esp + 0x134u;  // 004DF363 lea edx, [esp+0x134]
    Push(c, c.edx);  // 004DF36A push edx
    c.ecx = c.esp + 0x324u;  // 004DF36B lea ecx, [esp+0x324]
    CallAt(c, 0x0011A170, 0x004DF377);  // 004DF372 call 0x0011A170
    Push(c, c.eax);  // 004DF377 push eax
    c.eax = c.esp + 0x2ACu;  // 004DF378 lea eax, [esp+0x2AC]
    Push(c, c.eax);  // 004DF37F push eax
    W8(c.esp + 0x31Cu, uint8_t(0x4u));  // 004DF380 mov byte ptr [esp+0x31C], 0x04
    W32(c.esp + 0x18u, 0x8BA57D74u);  // 004DF388 mov dword ptr [esp+0x18], 0x8BA57D74
    CallAt(c, 0x0011D8B0, 0x004DF395);  // 004DF390 call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004DF395 mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004DF39B add esp, 0x08
    Push(c, c.eax);  // 004DF39E push eax
    c.ecx = c.ecx + 0x19Cu;  // 004DF39F add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004DF3AA);  // 004DF3A5 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004DF3AA lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004DF3AE push ecx
    c.ebp = c.eax;  // 004DF3AF mov ebp, eax
    c.edx = c.esp + 0x30u;  // 004DF3B1 lea edx, [esp+0x30]
    Push(c, c.edx);  // 004DF3B5 push edx
    c.ecx = c.ebp;  // 004DF3B6 mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004DF3BD);  // 004DF3B8 call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004DF3BD mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x2Cu);  // 004DF3C0 mov eax, [esp+0x2C]
    if (c.eax == c.ecx) {  // 004DF3C6 jnz 0x004DF3F7
        c.eax = c.esp + 0x15Cu;  // 004DF3C8 lea eax, [esp+0x15C]
        Push(c, c.eax);  // 004DF3CF push eax
        c.ecx = c.esp + 0x2F8u;  // 004DF3D0 lea ecx, [esp+0x2F8]
        Push(c, c.ecx);  // 004DF3D7 push ecx
        c.ecx = c.ebp;  // 004DF3D8 mov ecx, ebp
        W32(c.esp + 0x164u, 0x8BA57D74u);  // 004DF3DA mov dword ptr [esp+0x164], 0x8BA57D74
        W32(c.esp + 0x168u, c.ebx);  // 004DF3E5 mov [esp+0x168], ebx
        CallAt(c, 0x004608A0, 0x004DF3F1);  // 004DF3EC call 0x004608A0
        c.eax = R32(c.eax);  // 004DF3F1 mov eax, [eax]
        W32(c.esp + 0x2Cu, c.eax);  // 004DF3F3 mov [esp+0x2C], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004DF3F7 mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DF3FA movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004DF402 lea edx, [esp+0x324]
    Push(c, c.edx);  // 004DF409 push edx
    c.eax = c.esp + 0xE8u;  // 004DF40A lea eax, [esp+0xE8]
    Push(c, c.eax);  // 004DF411 push eax
    Push(c, c.esi);  // 004DF412 push esi
    W32(c.esp + 0xF0u, c.xmm[0].u[0]);  // 004DF413 movss [esp+0xF0], xmm0
    W32(c.esp + 0xF4u, c.xmm[0].u[0]);  // 004DF41C movss [esp+0xF4], xmm0
    W32(c.esp + 0xF8u, c.xmm[0].u[0]);  // 004DF425 movss [esp+0xF8], xmm0
    CallAt(c, R32(0x922620u), 0x004DF434);  // 004DF42E call [0x00922620]
    c.ecx = R32(c.esp + 0xF0u);  // 004DF434 mov ecx, [esp+0xF0]
    c.edx = R32(c.esp + 0xF4u);  // 004DF43B mov edx, [esp+0xF4]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DF442 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0xF8u);  // 004DF44A mov eax, [esp+0xF8]
    W32(c.esp + 0x258u, c.ecx);  // 004DF451 mov [esp+0x258], ecx
    c.ecx = c.esp + 0x330u;  // 004DF458 lea ecx, [esp+0x330]
    W32(c.esp + 0x25Cu, c.edx);  // 004DF45F mov [esp+0x25C], edx
    Push(c, c.ecx);  // 004DF466 push ecx
    c.edx = c.esp + 0xC4u;  // 004DF467 lea edx, [esp+0xC4]
    Push(c, c.edx);  // 004DF46E push edx
    Push(c, c.esi);  // 004DF46F push esi
    W32(c.esp + 0x26Cu, c.eax);  // 004DF470 mov [esp+0x26C], eax
    W32(c.esp + 0xCCu, c.xmm[0].u[0]);  // 004DF477 movss [esp+0xCC], xmm0
    W32(c.esp + 0xD0u, c.xmm[0].u[0]);  // 004DF480 movss [esp+0xD0], xmm0
    W32(c.esp + 0xD4u, c.xmm[0].u[0]);  // 004DF489 movss [esp+0xD4], xmm0
    CallAt(c, R32(0x92261Cu), 0x004DF498);  // 004DF492 call [0x0092261C]
    c.eax = R32(c.esp + 0xCCu);  // 004DF498 mov eax, [esp+0xCC]
    c.ecx = R32(c.esp + 0xD0u);  // 004DF49F mov ecx, [esp+0xD0]
    c.edx = R32(c.esp + 0xD4u);  // 004DF4A6 mov edx, [esp+0xD4]
    Push(c, c.ebp);  // 004DF4AD push ebp
    W32(c.esp + 0x238u, c.eax);  // 004DF4AE mov [esp+0x238], eax
    c.eax = c.esp + 0x268u;  // 004DF4B5 lea eax, [esp+0x268]
    Push(c, c.eax);  // 004DF4BC push eax
    W32(c.esp + 0x240u, c.ecx);  // 004DF4BD mov [esp+0x240], ecx
    c.ecx = c.esp + 0x23Cu;  // 004DF4C4 lea ecx, [esp+0x23C]
    Push(c, c.ecx);  // 004DF4CB push ecx
    Push(c, 0x54E3B2B6u);  // 004DF4CC push 0x54E3B2B6
    Push(c, c.edi);  // 004DF4D1 push edi
    W32(c.esp + 0x250u, c.edx);  // 004DF4D2 mov [esp+0x250], edx
    CallAt(c, R32(0x9224C0u), 0x004DF4DF);  // 004DF4D9 call [0x009224C0]
    c.ecx = c.esp + 0x160u;  // 004DF4DF lea ecx, [esp+0x160]
    goto loc_004DF2E8;  // 004DF4E6 jmp 0x004DF2E8
loc_004DF4EB:
    c.edx = c.esp + 0x144u;  // 004DF4EB lea edx, [esp+0x144]
    Push(c, c.edx);  // 004DF4F2 push edx
    c.ecx = c.esp + 0x324u;  // 004DF4F3 lea ecx, [esp+0x324]
    CallAt(c, 0x0011A170, 0x004DF4FF);  // 004DF4FA call 0x0011A170
    Push(c, c.eax);  // 004DF4FF push eax
    c.eax = c.esp + 0x2BCu;  // 004DF500 lea eax, [esp+0x2BC]
    Push(c, c.eax);  // 004DF507 push eax
    W8(c.esp + 0x31Cu, uint8_t(0x5u));  // 004DF508 mov byte ptr [esp+0x31C], 0x05
    W32(c.esp + 0x18u, 0xBEBBF706u);  // 004DF510 mov dword ptr [esp+0x18], 0xBEBBF706
    CallAt(c, 0x0011D8B0, 0x004DF51D);  // 004DF518 call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004DF51D mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004DF523 add esp, 0x08
    Push(c, c.eax);  // 004DF526 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004DF527 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004DF532);  // 004DF52D call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004DF532 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004DF536 push ecx
    c.ebp = c.eax;  // 004DF537 mov ebp, eax
    c.edx = c.esp + 0x28u;  // 004DF539 lea edx, [esp+0x28]
    Push(c, c.edx);  // 004DF53D push edx
    c.ecx = c.ebp;  // 004DF53E mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004DF545);  // 004DF540 call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004DF545 mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x24u);  // 004DF548 mov eax, [esp+0x24]
    if (c.eax == c.ecx) {  // 004DF54E jnz 0x004DF57F
        c.eax = c.esp + 0x16Cu;  // 004DF550 lea eax, [esp+0x16C]
        Push(c, c.eax);  // 004DF557 push eax
        c.ecx = c.esp + 0x2C0u;  // 004DF558 lea ecx, [esp+0x2C0]
        Push(c, c.ecx);  // 004DF55F push ecx
        c.ecx = c.ebp;  // 004DF560 mov ecx, ebp
        W32(c.esp + 0x174u, 0xBEBBF706u);  // 004DF562 mov dword ptr [esp+0x174], 0xBEBBF706
        W32(c.esp + 0x178u, c.ebx);  // 004DF56D mov [esp+0x178], ebx
        CallAt(c, 0x004608A0, 0x004DF579);  // 004DF574 call 0x004608A0
        c.eax = R32(c.eax);  // 004DF579 mov eax, [eax]
        W32(c.esp + 0x24u, c.eax);  // 004DF57B mov [esp+0x24], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004DF57F mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DF582 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004DF58A lea edx, [esp+0x324]
    Push(c, c.edx);  // 004DF591 push edx
    c.eax = c.esp + 0x4Cu;  // 004DF592 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 004DF596 push eax
    Push(c, c.esi);  // 004DF597 push esi
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 004DF598 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 004DF59E movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 004DF5A4 movss [esp+0x5C], xmm0
    CallAt(c, R32(0x922620u), 0x004DF5B0);  // 004DF5AA call [0x00922620]
    c.ecx = R32(c.esp + 0x54u);  // 004DF5B0 mov ecx, [esp+0x54]
    c.edx = R32(c.esp + 0x58u);  // 004DF5B4 mov edx, [esp+0x58]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DF5B8 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x5Cu);  // 004DF5C0 mov eax, [esp+0x5C]
    W32(c.esp + 0x1BCu, c.ecx);  // 004DF5C4 mov [esp+0x1BC], ecx
    c.ecx = c.esp + 0x330u;  // 004DF5CB lea ecx, [esp+0x330]
    W32(c.esp + 0x1C0u, c.edx);  // 004DF5D2 mov [esp+0x1C0], edx
    Push(c, c.ecx);  // 004DF5D9 push ecx
    c.edx = c.esp + 0x70u;  // 004DF5DA lea edx, [esp+0x70]
    Push(c, c.edx);  // 004DF5DE push edx
    Push(c, c.esi);  // 004DF5DF push esi
    W32(c.esp + 0x1D0u, c.eax);  // 004DF5E0 mov [esp+0x1D0], eax
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 004DF5E7 movss [esp+0x78], xmm0
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 004DF5ED movss [esp+0x7C], xmm0
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 004DF5F3 movss [esp+0x80], xmm0
    CallAt(c, R32(0x92261Cu), 0x004DF602);  // 004DF5FC call [0x0092261C]
    c.eax = R32(c.esp + 0x78u);  // 004DF602 mov eax, [esp+0x78]
    c.ecx = R32(c.esp + 0x7Cu);  // 004DF606 mov ecx, [esp+0x7C]
    c.edx = R32(c.esp + 0x80u);  // 004DF60A mov edx, [esp+0x80]
    Push(c, c.ebp);  // 004DF611 push ebp
    W32(c.esp + 0x1E4u, c.eax);  // 004DF612 mov [esp+0x1E4], eax
    c.eax = c.esp + 0x1CCu;  // 004DF619 lea eax, [esp+0x1CC]
    Push(c, c.eax);  // 004DF620 push eax
    W32(c.esp + 0x1ECu, c.ecx);  // 004DF621 mov [esp+0x1EC], ecx
    c.ecx = c.esp + 0x1E8u;  // 004DF628 lea ecx, [esp+0x1E8]
    Push(c, c.ecx);  // 004DF62F push ecx
    Push(c, 0x54E3B2B6u);  // 004DF630 push 0x54E3B2B6
    Push(c, c.edi);  // 004DF635 push edi
    W32(c.esp + 0x1FCu, c.edx);  // 004DF636 mov [esp+0x1FC], edx
    CallAt(c, R32(0x9224C0u), 0x004DF643);  // 004DF63D call [0x009224C0]
    c.ecx = c.esp + 0x170u;  // 004DF643 lea ecx, [esp+0x170]
    goto loc_004DFB74;  // 004DF64A jmp 0x004DFB74
loc_004DF64F:
    Push(c, c.ecx);  // 004DF64F push ecx
    c.eax = c.esp;  // 004DF650 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004DF652 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 004DF656 mov [eax], esi
    CallAt(c, 0x00129400, 0x004DF65D);  // 004DF658 call 0x00129400
    c.ecx = R32(c.eax);  // 004DF65D mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 004DF65F add esp, 0x04
    ua = c.ecx; ub = 0x3798B4u;
    c.ecx = c.esp + 0x320u;  // 004DF668 lea ecx, [esp+0x320]
    if (ua != ub) goto loc_004DFB9F;  // 004DF66F jnz 0x004DFB9F
    c.edx = c.esp + 0x13Cu;  // 004DF675 lea edx, [esp+0x13C]
    Push(c, c.edx);  // 004DF67C push edx
    CallAt(c, 0x0011A170, 0x004DF682);  // 004DF67D call 0x0011A170
    Push(c, c.eax);  // 004DF682 push eax
    c.eax = c.esp + 0x2A0u;  // 004DF683 lea eax, [esp+0x2A0]
    Push(c, c.eax);  // 004DF68A push eax
    W8(c.esp + 0x31Cu, uint8_t(0x6u));  // 004DF68B mov byte ptr [esp+0x31C], 0x06
    W32(c.esp + 0x18u, 0x95F5A760u);  // 004DF693 mov dword ptr [esp+0x18], 0x95F5A760
    CallAt(c, 0x0011D8B0, 0x004DF6A0);  // 004DF69B call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004DF6A0 mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004DF6A6 add esp, 0x08
    Push(c, c.eax);  // 004DF6A9 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004DF6AA add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004DF6B5);  // 004DF6B0 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004DF6B5 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004DF6B9 push ecx
    c.ebp = c.eax;  // 004DF6BA mov ebp, eax
    c.edx = c.esp + 0x18u;  // 004DF6BC lea edx, [esp+0x18]
    Push(c, c.edx);  // 004DF6C0 push edx
    c.ecx = c.ebp;  // 004DF6C1 mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004DF6C8);  // 004DF6C3 call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004DF6C8 mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x14u);  // 004DF6CB mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 004DF6D1 jnz 0x004DF702
        c.eax = c.esp + 0x17Cu;  // 004DF6D3 lea eax, [esp+0x17C]
        Push(c, c.eax);  // 004DF6DA push eax
        c.ecx = c.esp + 0x2D0u;  // 004DF6DB lea ecx, [esp+0x2D0]
        Push(c, c.ecx);  // 004DF6E2 push ecx
        c.ecx = c.ebp;  // 004DF6E3 mov ecx, ebp
        W32(c.esp + 0x184u, 0x95F5A760u);  // 004DF6E5 mov dword ptr [esp+0x184], 0x95F5A760
        W32(c.esp + 0x188u, c.ebx);  // 004DF6F0 mov [esp+0x188], ebx
        CallAt(c, 0x004608A0, 0x004DF6FC);  // 004DF6F7 call 0x004608A0
        c.eax = R32(c.eax);  // 004DF6FC mov eax, [eax]
        W32(c.esp + 0x14u, c.eax);  // 004DF6FE mov [esp+0x14], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004DF702 mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DF705 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004DF70D lea edx, [esp+0x324]
    Push(c, c.edx);  // 004DF714 push edx
    c.eax = c.esp + 0x7Cu;  // 004DF715 lea eax, [esp+0x7C]
    Push(c, c.eax);  // 004DF719 push eax
    Push(c, c.esi);  // 004DF71A push esi
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 004DF71B movss [esp+0x84], xmm0
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 004DF724 movss [esp+0x88], xmm0
    W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 004DF72D movss [esp+0x8C], xmm0
    CallAt(c, R32(0x922620u), 0x004DF73C);  // 004DF736 call [0x00922620]
    c.ecx = R32(c.esp + 0x84u);  // 004DF73C mov ecx, [esp+0x84]
    c.edx = R32(c.esp + 0x88u);  // 004DF743 mov edx, [esp+0x88]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DF74A movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x8Cu);  // 004DF752 mov eax, [esp+0x8C]
    W32(c.esp + 0x1ECu, c.ecx);  // 004DF759 mov [esp+0x1EC], ecx
    c.ecx = c.esp + 0x330u;  // 004DF760 lea ecx, [esp+0x330]
    W32(c.esp + 0x1F0u, c.edx);  // 004DF767 mov [esp+0x1F0], edx
    Push(c, c.ecx);  // 004DF76E push ecx
    c.edx = c.esp + 0xA0u;  // 004DF76F lea edx, [esp+0xA0]
    Push(c, c.edx);  // 004DF776 push edx
    Push(c, c.esi);  // 004DF777 push esi
    W32(c.esp + 0x200u, c.eax);  // 004DF778 mov [esp+0x200], eax
    W32(c.esp + 0xA8u, c.xmm[0].u[0]);  // 004DF77F movss [esp+0xA8], xmm0
    W32(c.esp + 0xACu, c.xmm[0].u[0]);  // 004DF788 movss [esp+0xAC], xmm0
    W32(c.esp + 0xB0u, c.xmm[0].u[0]);  // 004DF791 movss [esp+0xB0], xmm0
    CallAt(c, R32(0x92261Cu), 0x004DF7A0);  // 004DF79A call [0x0092261C]
    c.eax = R32(c.esp + 0xA8u);  // 004DF7A0 mov eax, [esp+0xA8]
    c.ecx = R32(c.esp + 0xACu);  // 004DF7A7 mov ecx, [esp+0xAC]
    c.edx = R32(c.esp + 0xB0u);  // 004DF7AE mov edx, [esp+0xB0]
    Push(c, c.ebp);  // 004DF7B5 push ebp
    W32(c.esp + 0x214u, c.eax);  // 004DF7B6 mov [esp+0x214], eax
    c.eax = c.esp + 0x1FCu;  // 004DF7BD lea eax, [esp+0x1FC]
    Push(c, c.eax);  // 004DF7C4 push eax
    W32(c.esp + 0x21Cu, c.ecx);  // 004DF7C5 mov [esp+0x21C], ecx
    c.ecx = c.esp + 0x218u;  // 004DF7CC lea ecx, [esp+0x218]
    Push(c, c.ecx);  // 004DF7D3 push ecx
    Push(c, 0x54E3B2B6u);  // 004DF7D4 push 0x54E3B2B6
    Push(c, c.edi);  // 004DF7D9 push edi
    W32(c.esp + 0x22Cu, c.edx);  // 004DF7DA mov [esp+0x22C], edx
    CallAt(c, R32(0x9224C0u), 0x004DF7E7);  // 004DF7E1 call [0x009224C0]
    c.ecx = c.esp + 0x168u;  // 004DF7E7 lea ecx, [esp+0x168]
loc_004DF7EE:
    c.esp = c.esp + 0x2Cu;  // 004DF7EE add esp, 0x2C
    W8(c.esp + 0x314u, uint8_t((c.ebx & 0xFF)));  // 004DF7F1 mov byte ptr [esp+0x314], bl
    CallAt(c, 0x0011D640, 0x004DF7FD);  // 004DF7F8 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 004DF7FD mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 004DF802 push eax
    Push(c, c.ecx);  // 004DF803 push ecx
    c.eax = c.esp;  // 004DF804 mov eax, esp
    W32(c.eax, c.edi);  // 004DF806 mov [eax], edi
    W32(c.esp + 0x18u, c.esp);  // 004DF808 mov [esp+0x18], esp
    CallAt(c, 0x0011E570, 0x004DF811);  // 004DF80C call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004DF811 add esp, 0x08
    Push(c, c.ecx);  // 004DF814 push ecx
    c.eax = c.esp;  // 004DF815 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004DF817 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 004DF81B mov [eax], esi
    CallAt(c, 0x00129400, 0x004DF822);  // 004DF81D call 0x00129400
    c.ecx = R32(c.eax);  // 004DF822 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 004DF824 add esp, 0x04
    if (c.ecx != 0x3798B4u) goto loc_004DF9F1;  // 004DF82D jnz 0x004DF9F1
    Push(c, c.esi);  // 004DF833 push esi
    CallAt(c, R32(0x922B38u), 0x004DF83A);  // 004DF834 call [0x00922B38]
    x87_push(c, double(F(0x83EB94u)));  // 004DF83A fld [0x0083EB94]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 004DF840 fxch st1
    c.esp = c.esp + 0x4u;  // 004DF842 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 004DF845 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 004DF847 fstp st0
    if (da > db) {  // 004DF849 jbe 0x004DF852
        c.eax = 0x1u;  // 004DF84B mov eax, 0x01
        goto loc_004DF854;  // 004DF850 jmp 0x004DF854
    }
    c.eax = 0u;  // 004DF852 xor eax, eax
loc_004DF854:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004DF854 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 004DF85F lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004DF9F1;  // 004DF863 jnp 0x004DF9F1
    c.edx = c.esp + 0x14Cu;  // 004DF869 lea edx, [esp+0x14C]
    Push(c, c.edx);  // 004DF870 push edx
    c.ecx = c.esp + 0x324u;  // 004DF871 lea ecx, [esp+0x324]
    CallAt(c, 0x0011A170, 0x004DF87D);  // 004DF878 call 0x0011A170
    Push(c, c.eax);  // 004DF87D push eax
    c.eax = c.esp + 0x2B0u;  // 004DF87E lea eax, [esp+0x2B0]
    Push(c, c.eax);  // 004DF885 push eax
    W8(c.esp + 0x31Cu, uint8_t(0x7u));  // 004DF886 mov byte ptr [esp+0x31C], 0x07
    W32(c.esp + 0x18u, 0x8BA57D6Au);  // 004DF88E mov dword ptr [esp+0x18], 0x8BA57D6A
    CallAt(c, 0x0011D8B0, 0x004DF89B);  // 004DF896 call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004DF89B mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004DF8A1 add esp, 0x08
    Push(c, c.eax);  // 004DF8A4 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004DF8A5 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004DF8B0);  // 004DF8AB call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004DF8B0 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004DF8B4 push ecx
    c.ebp = c.eax;  // 004DF8B5 mov ebp, eax
    c.edx = c.esp + 0x1Cu;  // 004DF8B7 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004DF8BB push edx
    c.ecx = c.ebp;  // 004DF8BC mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004DF8C3);  // 004DF8BE call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004DF8C3 mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x18u);  // 004DF8C6 mov eax, [esp+0x18]
    if (c.eax == c.ecx) {  // 004DF8CC jnz 0x004DF8FD
        c.eax = c.esp + 0x18Cu;  // 004DF8CE lea eax, [esp+0x18C]
        Push(c, c.eax);  // 004DF8D5 push eax
        c.ecx = c.esp + 0x2F0u;  // 004DF8D6 lea ecx, [esp+0x2F0]
        Push(c, c.ecx);  // 004DF8DD push ecx
        c.ecx = c.ebp;  // 004DF8DE mov ecx, ebp
        W32(c.esp + 0x194u, 0x8BA57D6Au);  // 004DF8E0 mov dword ptr [esp+0x194], 0x8BA57D6A
        W32(c.esp + 0x198u, c.ebx);  // 004DF8EB mov [esp+0x198], ebx
        CallAt(c, 0x004608A0, 0x004DF8F7);  // 004DF8F2 call 0x004608A0
        c.eax = R32(c.eax);  // 004DF8F7 mov eax, [eax]
        W32(c.esp + 0x18u, c.eax);  // 004DF8F9 mov [esp+0x18], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004DF8FD mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DF900 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004DF908 lea edx, [esp+0x324]
    Push(c, c.edx);  // 004DF90F push edx
    c.eax = c.esp + 0xACu;  // 004DF910 lea eax, [esp+0xAC]
    Push(c, c.eax);  // 004DF917 push eax
    Push(c, c.esi);  // 004DF918 push esi
    W32(c.esp + 0xB4u, c.xmm[0].u[0]);  // 004DF919 movss [esp+0xB4], xmm0
    W32(c.esp + 0xB8u, c.xmm[0].u[0]);  // 004DF922 movss [esp+0xB8], xmm0
    W32(c.esp + 0xBCu, c.xmm[0].u[0]);  // 004DF92B movss [esp+0xBC], xmm0
    CallAt(c, R32(0x922620u), 0x004DF93A);  // 004DF934 call [0x00922620]
    c.ecx = R32(c.esp + 0xB4u);  // 004DF93A mov ecx, [esp+0xB4]
    c.edx = R32(c.esp + 0xB8u);  // 004DF941 mov edx, [esp+0xB8]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DF948 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0xBCu);  // 004DF950 mov eax, [esp+0xBC]
    W32(c.esp + 0x21Cu, c.ecx);  // 004DF957 mov [esp+0x21C], ecx
    c.ecx = c.esp + 0x330u;  // 004DF95E lea ecx, [esp+0x330]
    W32(c.esp + 0x220u, c.edx);  // 004DF965 mov [esp+0x220], edx
    Push(c, c.ecx);  // 004DF96C push ecx
    c.edx = c.esp + 0xD0u;  // 004DF96D lea edx, [esp+0xD0]
    Push(c, c.edx);  // 004DF974 push edx
    Push(c, c.esi);  // 004DF975 push esi
    W32(c.esp + 0x230u, c.eax);  // 004DF976 mov [esp+0x230], eax
    W32(c.esp + 0xD8u, c.xmm[0].u[0]);  // 004DF97D movss [esp+0xD8], xmm0
    W32(c.esp + 0xDCu, c.xmm[0].u[0]);  // 004DF986 movss [esp+0xDC], xmm0
    W32(c.esp + 0xE0u, c.xmm[0].u[0]);  // 004DF98F movss [esp+0xE0], xmm0
    CallAt(c, R32(0x92261Cu), 0x004DF99E);  // 004DF998 call [0x0092261C]
    c.eax = R32(c.esp + 0xD8u);  // 004DF99E mov eax, [esp+0xD8]
    c.ecx = R32(c.esp + 0xDCu);  // 004DF9A5 mov ecx, [esp+0xDC]
    c.edx = R32(c.esp + 0xE0u);  // 004DF9AC mov edx, [esp+0xE0]
    Push(c, c.ebp);  // 004DF9B3 push ebp
    W32(c.esp + 0x244u, c.eax);  // 004DF9B4 mov [esp+0x244], eax
    c.eax = c.esp + 0x22Cu;  // 004DF9BB lea eax, [esp+0x22C]
    Push(c, c.eax);  // 004DF9C2 push eax
    W32(c.esp + 0x24Cu, c.ecx);  // 004DF9C3 mov [esp+0x24C], ecx
    c.ecx = c.esp + 0x248u;  // 004DF9CA lea ecx, [esp+0x248]
    Push(c, c.ecx);  // 004DF9D1 push ecx
    Push(c, 0x54E3B2B6u);  // 004DF9D2 push 0x54E3B2B6
    Push(c, c.edi);  // 004DF9D7 push edi
    W32(c.esp + 0x25Cu, c.edx);  // 004DF9D8 mov [esp+0x25C], edx
    CallAt(c, R32(0x9224C0u), 0x004DF9E5);  // 004DF9DF call [0x009224C0]
    c.ecx = c.esp + 0x178u;  // 004DF9E5 lea ecx, [esp+0x178]
    goto loc_004DF7EE;  // 004DF9EC jmp 0x004DF7EE
loc_004DF9F1:
    c.edx = c.esp + 0x130u;  // 004DF9F1 lea edx, [esp+0x130]
    Push(c, c.edx);  // 004DF9F8 push edx
    c.ecx = c.esp + 0x324u;  // 004DF9F9 lea ecx, [esp+0x324]
    CallAt(c, 0x0011A170, 0x004DFA05);  // 004DFA00 call 0x0011A170
    Push(c, c.eax);  // 004DFA05 push eax
    c.eax = c.esp + 0x2A8u;  // 004DFA06 lea eax, [esp+0x2A8]
    Push(c, c.eax);  // 004DFA0D push eax
    W8(c.esp + 0x31Cu, uint8_t(0x8u));  // 004DFA0E mov byte ptr [esp+0x31C], 0x08
    W32(c.esp + 0x18u, 0xBEB4F706u);  // 004DFA16 mov dword ptr [esp+0x18], 0xBEB4F706
    CallAt(c, 0x0011D8B0, 0x004DFA23);  // 004DFA1E call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004DFA23 mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004DFA29 add esp, 0x08
    Push(c, c.eax);  // 004DFA2C push eax
    c.ecx = c.ecx + 0x19Cu;  // 004DFA2D add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004DFA38);  // 004DFA33 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004DFA38 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004DFA3C push ecx
    c.ebp = c.eax;  // 004DFA3D mov ebp, eax
    c.edx = c.esp + 0x24u;  // 004DFA3F lea edx, [esp+0x24]
    Push(c, c.edx);  // 004DFA43 push edx
    c.ecx = c.ebp;  // 004DFA44 mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004DFA4B);  // 004DFA46 call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004DFA4B mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x20u);  // 004DFA4E mov eax, [esp+0x20]
    if (c.eax == c.ecx) {  // 004DFA54 jnz 0x004DFA85
        c.eax = c.esp + 0x19Cu;  // 004DFA56 lea eax, [esp+0x19C]
        Push(c, c.eax);  // 004DFA5D push eax
        c.ecx = c.esp + 0x2E0u;  // 004DFA5E lea ecx, [esp+0x2E0]
        Push(c, c.ecx);  // 004DFA65 push ecx
        c.ecx = c.ebp;  // 004DFA66 mov ecx, ebp
        W32(c.esp + 0x1A4u, 0xBEB4F706u);  // 004DFA68 mov dword ptr [esp+0x1A4], 0xBEB4F706
        W32(c.esp + 0x1A8u, c.ebx);  // 004DFA73 mov [esp+0x1A8], ebx
        CallAt(c, 0x004608A0, 0x004DFA7F);  // 004DFA7A call 0x004608A0
        c.eax = R32(c.eax);  // 004DFA7F mov eax, [eax]
        W32(c.esp + 0x20u, c.eax);  // 004DFA81 mov [esp+0x20], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004DFA85 mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DFA88 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004DFA90 lea edx, [esp+0x324]
    Push(c, c.edx);  // 004DFA97 push edx
    c.eax = c.esp + 0xDCu;  // 004DFA98 lea eax, [esp+0xDC]
    Push(c, c.eax);  // 004DFA9F push eax
    Push(c, c.esi);  // 004DFAA0 push esi
    W32(c.esp + 0xE4u, c.xmm[0].u[0]);  // 004DFAA1 movss [esp+0xE4], xmm0
    W32(c.esp + 0xE8u, c.xmm[0].u[0]);  // 004DFAAA movss [esp+0xE8], xmm0
    W32(c.esp + 0xECu, c.xmm[0].u[0]);  // 004DFAB3 movss [esp+0xEC], xmm0
    CallAt(c, R32(0x922620u), 0x004DFAC2);  // 004DFABC call [0x00922620]
    c.ecx = R32(c.esp + 0xE4u);  // 004DFAC2 mov ecx, [esp+0xE4]
    c.edx = R32(c.esp + 0xE8u);  // 004DFAC9 mov edx, [esp+0xE8]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DFAD0 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0xECu);  // 004DFAD8 mov eax, [esp+0xEC]
    W32(c.esp + 0x24Cu, c.ecx);  // 004DFADF mov [esp+0x24C], ecx
    c.ecx = c.esp + 0x330u;  // 004DFAE6 lea ecx, [esp+0x330]
    W32(c.esp + 0x250u, c.edx);  // 004DFAED mov [esp+0x250], edx
    Push(c, c.ecx);  // 004DFAF4 push ecx
    c.edx = c.esp + 0x100u;  // 004DFAF5 lea edx, [esp+0x100]
    Push(c, c.edx);  // 004DFAFC push edx
    Push(c, c.esi);  // 004DFAFD push esi
    W32(c.esp + 0x260u, c.eax);  // 004DFAFE mov [esp+0x260], eax
    W32(c.esp + 0x108u, c.xmm[0].u[0]);  // 004DFB05 movss [esp+0x108], xmm0
    W32(c.esp + 0x10Cu, c.xmm[0].u[0]);  // 004DFB0E movss [esp+0x10C], xmm0
    W32(c.esp + 0x110u, c.xmm[0].u[0]);  // 004DFB17 movss [esp+0x110], xmm0
    CallAt(c, R32(0x92261Cu), 0x004DFB26);  // 004DFB20 call [0x0092261C]
    c.eax = R32(c.esp + 0x108u);  // 004DFB26 mov eax, [esp+0x108]
    c.ecx = R32(c.esp + 0x10Cu);  // 004DFB2D mov ecx, [esp+0x10C]
    c.edx = R32(c.esp + 0x110u);  // 004DFB34 mov edx, [esp+0x110]
    Push(c, c.ebp);  // 004DFB3B push ebp
    W32(c.esp + 0x274u, c.eax);  // 004DFB3C mov [esp+0x274], eax
    c.eax = c.esp + 0x25Cu;  // 004DFB43 lea eax, [esp+0x25C]
    Push(c, c.eax);  // 004DFB4A push eax
    W32(c.esp + 0x27Cu, c.ecx);  // 004DFB4B mov [esp+0x27C], ecx
    c.ecx = c.esp + 0x278u;  // 004DFB52 lea ecx, [esp+0x278]
    Push(c, c.ecx);  // 004DFB59 push ecx
    Push(c, 0x54E3B2B6u);  // 004DFB5A push 0x54E3B2B6
    Push(c, c.edi);  // 004DFB5F push edi
    W32(c.esp + 0x28Cu, c.edx);  // 004DFB60 mov [esp+0x28C], edx
    CallAt(c, R32(0x9224C0u), 0x004DFB6D);  // 004DFB67 call [0x009224C0]
    c.ecx = c.esp + 0x15Cu;  // 004DFB6D lea ecx, [esp+0x15C]
loc_004DFB74:
    c.esp = c.esp + 0x2Cu;  // 004DFB74 add esp, 0x2C
    W8(c.esp + 0x314u, uint8_t((c.ebx & 0xFF)));  // 004DFB77 mov byte ptr [esp+0x314], bl
    CallAt(c, 0x0011D640, 0x004DFB83);  // 004DFB7E call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 004DFB83 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 004DFB88 push eax
    Push(c, c.ecx);  // 004DFB89 push ecx
    c.eax = c.esp;  // 004DFB8A mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004DFB8C mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 004DFB90 mov [eax], edi
    CallAt(c, 0x0011E570, 0x004DFB97);  // 004DFB92 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004DFB97 add esp, 0x08
    goto loc_004DF110;  // 004DFB9A jmp 0x004DF110
loc_004DFB9F:
    c.edx = c.esp + 0x138u;  // 004DFB9F lea edx, [esp+0x138]
    Push(c, c.edx);  // 004DFBA6 push edx
    CallAt(c, 0x0011A170, 0x004DFBAC);  // 004DFBA7 call 0x0011A170
    Push(c, c.eax);  // 004DFBAC push eax
    c.eax = c.esp + 0x2B8u;  // 004DFBAD lea eax, [esp+0x2B8]
    Push(c, c.eax);  // 004DFBB4 push eax
    W8(c.esp + 0x31Cu, uint8_t(0x9u));  // 004DFBB5 mov byte ptr [esp+0x31C], 0x09
    W32(c.esp + 0x18u, 0x8AA69263u);  // 004DFBBD mov dword ptr [esp+0x18], 0x8AA69263
    CallAt(c, 0x0011D8B0, 0x004DFBCA);  // 004DFBC5 call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004DFBCA mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004DFBD0 add esp, 0x08
    Push(c, c.eax);  // 004DFBD3 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004DFBD4 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004DFBDF);  // 004DFBDA call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004DFBDF lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004DFBE3 push ecx
    c.ebp = c.eax;  // 004DFBE4 mov ebp, eax
    c.edx = c.esp + 0x2Cu;  // 004DFBE6 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 004DFBEA push edx
    c.ecx = c.ebp;  // 004DFBEB mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004DFBF2);  // 004DFBED call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004DFBF2 mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x28u);  // 004DFBF5 mov eax, [esp+0x28]
    if (c.eax == c.ecx) {  // 004DFBFB jnz 0x004DFC2C
        c.eax = c.esp + 0x164u;  // 004DFBFD lea eax, [esp+0x164]
        Push(c, c.eax);  // 004DFC04 push eax
        c.ecx = c.esp + 0x300u;  // 004DFC05 lea ecx, [esp+0x300]
        Push(c, c.ecx);  // 004DFC0C push ecx
        c.ecx = c.ebp;  // 004DFC0D mov ecx, ebp
        W32(c.esp + 0x16Cu, 0x8AA69263u);  // 004DFC0F mov dword ptr [esp+0x16C], 0x8AA69263
        W32(c.esp + 0x170u, c.ebx);  // 004DFC1A mov [esp+0x170], ebx
        CallAt(c, 0x004608A0, 0x004DFC26);  // 004DFC21 call 0x004608A0
        c.eax = R32(c.eax);  // 004DFC26 mov eax, [eax]
        W32(c.esp + 0x28u, c.eax);  // 004DFC28 mov [esp+0x28], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004DFC2C mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DFC2F movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004DFC37 lea edx, [esp+0x324]
    Push(c, c.edx);  // 004DFC3E push edx
    c.eax = c.esp + 0x10Cu;  // 004DFC3F lea eax, [esp+0x10C]
    Push(c, c.eax);  // 004DFC46 push eax
    Push(c, c.esi);  // 004DFC47 push esi
    W32(c.esp + 0x114u, c.xmm[0].u[0]);  // 004DFC48 movss [esp+0x114], xmm0
    W32(c.esp + 0x118u, c.xmm[0].u[0]);  // 004DFC51 movss [esp+0x118], xmm0
    W32(c.esp + 0x11Cu, c.xmm[0].u[0]);  // 004DFC5A movss [esp+0x11C], xmm0
    CallAt(c, R32(0x922620u), 0x004DFC69);  // 004DFC63 call [0x00922620]
    c.ecx = R32(c.esp + 0x114u);  // 004DFC69 mov ecx, [esp+0x114]
    c.edx = R32(c.esp + 0x118u);  // 004DFC70 mov edx, [esp+0x118]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DFC77 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x11Cu);  // 004DFC7F mov eax, [esp+0x11C]
    W32(c.esp + 0x27Cu, c.ecx);  // 004DFC86 mov [esp+0x27C], ecx
    c.ecx = c.esp + 0x330u;  // 004DFC8D lea ecx, [esp+0x330]
    W32(c.esp + 0x280u, c.edx);  // 004DFC94 mov [esp+0x280], edx
    Push(c, c.ecx);  // 004DFC9B push ecx
    c.edx = c.esp + 0x130u;  // 004DFC9C lea edx, [esp+0x130]
    Push(c, c.edx);  // 004DFCA3 push edx
    Push(c, c.esi);  // 004DFCA4 push esi
    W32(c.esp + 0x290u, c.eax);  // 004DFCA5 mov [esp+0x290], eax
    W32(c.esp + 0x138u, c.xmm[0].u[0]);  // 004DFCAC movss [esp+0x138], xmm0
    W32(c.esp + 0x13Cu, c.xmm[0].u[0]);  // 004DFCB5 movss [esp+0x13C], xmm0
    W32(c.esp + 0x140u, c.xmm[0].u[0]);  // 004DFCBE movss [esp+0x140], xmm0
    CallAt(c, R32(0x92261Cu), 0x004DFCCD);  // 004DFCC7 call [0x0092261C]
    c.eax = R32(c.esp + 0x138u);  // 004DFCCD mov eax, [esp+0x138]
    c.ecx = R32(c.esp + 0x13Cu);  // 004DFCD4 mov ecx, [esp+0x13C]
    c.edx = R32(c.esp + 0x140u);  // 004DFCDB mov edx, [esp+0x140]
    Push(c, c.ebp);  // 004DFCE2 push ebp
    W32(c.esp + 0x2A4u, c.eax);  // 004DFCE3 mov [esp+0x2A4], eax
    c.eax = c.esp + 0x28Cu;  // 004DFCEA lea eax, [esp+0x28C]
    Push(c, c.eax);  // 004DFCF1 push eax
    W32(c.esp + 0x2ACu, c.ecx);  // 004DFCF2 mov [esp+0x2AC], ecx
    c.ecx = c.esp + 0x2A8u;  // 004DFCF9 lea ecx, [esp+0x2A8]
    Push(c, c.ecx);  // 004DFD00 push ecx
    Push(c, 0x54E3B2B6u);  // 004DFD01 push 0x54E3B2B6
    Push(c, c.edi);  // 004DFD06 push edi
    W32(c.esp + 0x2BCu, c.edx);  // 004DFD07 mov [esp+0x2BC], edx
    CallAt(c, R32(0x9224C0u), 0x004DFD14);  // 004DFD0E call [0x009224C0]
    c.ecx = c.esp + 0x164u;  // 004DFD14 lea ecx, [esp+0x164]
    goto loc_004DFB74;  // 004DFD1B jmp 0x004DFB74
loc_004DFD20:
    c.edx = c.esp + 0x12Cu;  // 004DFD20 lea edx, [esp+0x12C]
    Push(c, c.edx);  // 004DFD27 push edx
    c.ecx = c.esp + 0x324u;  // 004DFD28 lea ecx, [esp+0x324]
    CallAt(c, 0x0011A170, 0x004DFD34);  // 004DFD2F call 0x0011A170
    Push(c, c.eax);  // 004DFD34 push eax
    c.eax = c.esp + 0x29Cu;  // 004DFD35 lea eax, [esp+0x29C]
    Push(c, c.eax);  // 004DFD3C push eax
    W8(c.esp + 0x31Cu, uint8_t(0xAu));  // 004DFD3D mov byte ptr [esp+0x31C], 0x0A
    W32(c.esp + 0x18u, 0x345EAC56u);  // 004DFD45 mov dword ptr [esp+0x18], 0x345EAC56
    CallAt(c, 0x0011D8B0, 0x004DFD52);  // 004DFD4D call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004DFD52 mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004DFD58 add esp, 0x08
    Push(c, c.eax);  // 004DFD5B push eax
    c.ecx = c.ecx + 0x19Cu;  // 004DFD5C add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004DFD67);  // 004DFD62 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004DFD67 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004DFD6B push ecx
    c.ebp = c.eax;  // 004DFD6C mov ebp, eax
    c.edx = c.esp + 0x34u;  // 004DFD6E lea edx, [esp+0x34]
    Push(c, c.edx);  // 004DFD72 push edx
    c.ecx = c.ebp;  // 004DFD73 mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004DFD7A);  // 004DFD75 call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004DFD7A mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x30u);  // 004DFD7D mov eax, [esp+0x30]
    if (c.eax == c.ecx) {  // 004DFD83 jnz 0x004DFDB4
        c.eax = c.esp + 0x154u;  // 004DFD85 lea eax, [esp+0x154]
        Push(c, c.eax);  // 004DFD8C push eax
        c.ecx = c.esp + 0x2C8u;  // 004DFD8D lea ecx, [esp+0x2C8]
        Push(c, c.ecx);  // 004DFD94 push ecx
        c.ecx = c.ebp;  // 004DFD95 mov ecx, ebp
        W32(c.esp + 0x15Cu, 0x345EAC56u);  // 004DFD97 mov dword ptr [esp+0x15C], 0x345EAC56
        W32(c.esp + 0x160u, c.ebx);  // 004DFDA2 mov [esp+0x160], ebx
        CallAt(c, 0x004608A0, 0x004DFDAE);  // 004DFDA9 call 0x004608A0
        c.eax = R32(c.eax);  // 004DFDAE mov eax, [eax]
        W32(c.esp + 0x30u, c.eax);  // 004DFDB0 mov [esp+0x30], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004DFDB4 mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DFDB7 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004DFDBF lea edx, [esp+0x324]
    Push(c, c.edx);  // 004DFDC6 push edx
    c.eax = c.esp + 0xD0u;  // 004DFDC7 lea eax, [esp+0xD0]
    Push(c, c.eax);  // 004DFDCE push eax
    Push(c, c.esi);  // 004DFDCF push esi
    W32(c.esp + 0xD8u, c.xmm[0].u[0]);  // 004DFDD0 movss [esp+0xD8], xmm0
    W32(c.esp + 0xDCu, c.xmm[0].u[0]);  // 004DFDD9 movss [esp+0xDC], xmm0
    W32(c.esp + 0xE0u, c.xmm[0].u[0]);  // 004DFDE2 movss [esp+0xE0], xmm0
    CallAt(c, R32(0x922620u), 0x004DFDF1);  // 004DFDEB call [0x00922620]
    c.ecx = R32(c.esp + 0xD8u);  // 004DFDF1 mov ecx, [esp+0xD8]
    c.edx = R32(c.esp + 0xDCu);  // 004DFDF8 mov edx, [esp+0xDC]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DFDFF movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0xE0u);  // 004DFE07 mov eax, [esp+0xE0]
    W32(c.esp + 0x1F8u, c.ecx);  // 004DFE0E mov [esp+0x1F8], ecx
    c.ecx = c.esp + 0x330u;  // 004DFE15 lea ecx, [esp+0x330]
    W32(c.esp + 0x1FCu, c.edx);  // 004DFE1C mov [esp+0x1FC], edx
    Push(c, c.ecx);  // 004DFE23 push ecx
    c.edx = c.esp + 0x64u;  // 004DFE24 lea edx, [esp+0x64]
    Push(c, c.edx);  // 004DFE28 push edx
    Push(c, c.esi);  // 004DFE29 push esi
    W32(c.esp + 0x20Cu, c.eax);  // 004DFE2A mov [esp+0x20C], eax
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 004DFE31 movss [esp+0x6C], xmm0
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 004DFE37 movss [esp+0x70], xmm0
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 004DFE3D movss [esp+0x74], xmm0
    CallAt(c, R32(0x92261Cu), 0x004DFE49);  // 004DFE43 call [0x0092261C]
    c.eax = R32(c.esp + 0x6Cu);  // 004DFE49 mov eax, [esp+0x6C]
    c.ecx = R32(c.esp + 0x70u);  // 004DFE4D mov ecx, [esp+0x70]
    c.edx = R32(c.esp + 0x74u);  // 004DFE51 mov edx, [esp+0x74]
    Push(c, c.ebp);  // 004DFE55 push ebp
    W32(c.esp + 0x1D8u, c.eax);  // 004DFE56 mov [esp+0x1D8], eax
    c.eax = c.esp + 0x208u;  // 004DFE5D lea eax, [esp+0x208]
    Push(c, c.eax);  // 004DFE64 push eax
    W32(c.esp + 0x1E0u, c.ecx);  // 004DFE65 mov [esp+0x1E0], ecx
    c.ecx = c.esp + 0x1DCu;  // 004DFE6C lea ecx, [esp+0x1DC]
    Push(c, c.ecx);  // 004DFE73 push ecx
    Push(c, 0x54E3B2B6u);  // 004DFE74 push 0x54E3B2B6
    Push(c, c.edi);  // 004DFE79 push edi
    W32(c.esp + 0x1F0u, c.edx);  // 004DFE7A mov [esp+0x1F0], edx
    CallAt(c, R32(0x9224C0u), 0x004DFE87);  // 004DFE81 call [0x009224C0]
    c.ecx = c.esp + 0x158u;  // 004DFE87 lea ecx, [esp+0x158]
loc_004DFE8E:
    c.esp = c.esp + 0x2Cu;  // 004DFE8E add esp, 0x2C
    W8(c.esp + 0x314u, uint8_t((c.ebx & 0xFF)));  // 004DFE91 mov byte ptr [esp+0x314], bl
    CallAt(c, 0x0011D640, 0x004DFE9D);  // 004DFE98 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 004DFE9D mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 004DFEA2 push eax
    Push(c, c.ecx);  // 004DFEA3 push ecx
    c.eax = c.esp;  // 004DFEA4 mov eax, esp
    W32(c.eax, c.edi);  // 004DFEA6 mov [eax], edi
    W32(c.esp + 0x18u, c.esp);  // 004DFEA8 mov [esp+0x18], esp
    CallAt(c, 0x0011E570, 0x004DFEB1);  // 004DFEAC call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004DFEB1 add esp, 0x08
loc_004DFEB4:
    Push(c, 0x3D4CCCCDu);  // 004DFEB4 push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x004DFEBE);  // 004DFEB9 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004DFEBE add esp, 0x04
    goto loc_004DED70;  // 004DFEC1 jmp 0x004DED70
}

// BroLvl_tunisia_WaitTillLoop_4DED66 (004DED66): a piece of FUN_004decb0 (+0xB6); the texts tag_driver; calls ScriptString_Equals, ScrHandle_GetString2C40, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, ScriptString_Release, Scr_WaitTill, ScrField_Default_59CB9DD1, Scr_Wait; the script interface's 0x922B38, 0x922620, 0x92261C, 0x9224C0; a loop; no return of its own (runs on or jumps on)
void BroLvl_tunisia_WaitTillLoop_4DED66(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    c.esp = c.esp;  // 004DED66 lea esp, [esp]
    c.ecx = c.ecx;  // 004DED6D lea ecx, [ecx]
loc_004DED70:
    c.ecx = c.esp + 0x324u;  // 004DED70 lea ecx, [esp+0x324]
    Push(c, 0x7F5C28u);  // 004DED77 push 0x7F5C28
    Push(c, c.ecx);  // 004DED7C push ecx
    CallAt(c, 0x0011D7C0, 0x004DED82);  // 004DED7D call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004DED82 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_004DFEB4;  // 004DED87 jz 0x004DFEB4
    Push(c, c.esi);  // 004DED8D push esi
    CallAt(c, R32(0x922B38u), 0x004DED94);  // 004DED8E call [0x00922B38]
    x87_push(c, double(F(0x83EB94u)));  // 004DED94 fld [0x0083EB94]
    c.esp = c.esp + 0x4u;  // 004DED9A add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 004DED9D fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 004DED9F fstp st0
    if (da > db) {  // 004DEDA1 jbe 0x004DEDAA
        c.eax = 0x1u;  // 004DEDA3 mov eax, 0x01
        goto loc_004DEDAC;  // 004DEDA8 jmp 0x004DEDAC
    }
    c.eax = 0u;  // 004DEDAA xor eax, eax
loc_004DEDAC:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004DEDAC cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 004DEDB7 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004DF110;  // 004DEDBB jnp 0x004DF110
loc_004DEDC1:
    Push(c, c.esi);  // 004DEDC1 push esi
    CallAt(c, R32(0x922B38u), 0x004DEDC8);  // 004DEDC2 call [0x00922B38]
    x87_push(c, double(F(0x83EB94u)));  // 004DEDC8 fld [0x0083EB94]
    c.esp = c.esp + 0x4u;  // 004DEDCE add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 004DEDD1 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 004DEDD3 fstp st0
    if (da > db) {  // 004DEDD5 jbe 0x004DEDDE
        c.eax = 0x1u;  // 004DEDD7 mov eax, 0x01
        goto loc_004DEDE0;  // 004DEDDC jmp 0x004DEDE0
    }
    c.eax = 0u;  // 004DEDDE xor eax, eax
loc_004DEDE0:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004DEDE0 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 004DEDEB lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.ecx = c.esp + 0x320u;  // 004DEDEF lea ecx, [esp+0x320]
    if (EvenParity(ua & ub)) {  // 004DEDF6 jnp 0x004DEFA0
        c.edx = c.esp + 0x140u;  // 004DEDFC lea edx, [esp+0x140]
        Push(c, c.edx);  // 004DEE03 push edx
        CallAt(c, 0x0011A170, 0x004DEE09);  // 004DEE04 call 0x0011A170
        Push(c, c.eax);  // 004DEE09 push eax
        c.eax = c.esp + 0x298u;  // 004DEE0A lea eax, [esp+0x298]
        Push(c, c.eax);  // 004DEE11 push eax
        W8(c.esp + 0x31Cu, uint8_t(0x1u));  // 004DEE12 mov byte ptr [esp+0x31C], 0x01
        W32(c.esp + 0x18u, 0x3453EC23u);  // 004DEE1A mov dword ptr [esp+0x18], 0x3453EC23
        CallAt(c, 0x0011D8B0, 0x004DEE27);  // 004DEE22 call 0x0011D8B0
        c.ecx = R32(0x921D6Cu);  // 004DEE27 mov ecx, [0x00921D6C]
        c.esp = c.esp + 0x8u;  // 004DEE2D add esp, 0x08
        Push(c, c.eax);  // 004DEE30 push eax
        c.ecx = c.ecx + 0x19Cu;  // 004DEE31 add ecx, 0x19C
        CallAt(c, 0x004641E0, 0x004DEE3C);  // 004DEE37 call 0x004641E0
        c.ecx = c.esp + 0x10u;  // 004DEE3C lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 004DEE40 push ecx
        c.ebp = c.eax;  // 004DEE41 mov ebp, eax
        c.edx = c.esp + 0x38u;  // 004DEE43 lea edx, [esp+0x38]
        Push(c, c.edx);  // 004DEE47 push edx
        c.ecx = c.ebp;  // 004DEE48 mov ecx, ebp
        CallAt(c, 0x0045E6D0, 0x004DEE4F);  // 004DEE4A call 0x0045E6D0
        c.ecx = R32(c.ebp + 0x8u);  // 004DEE4F mov ecx, [ebp+0x08]
        c.eax = R32(c.esp + 0x34u);  // 004DEE52 mov eax, [esp+0x34]
        if (c.eax == c.ecx) {  // 004DEE58 jnz 0x004DEE89
            c.eax = c.esp + 0x184u;  // 004DEE5A lea eax, [esp+0x184]
            Push(c, c.eax);  // 004DEE61 push eax
            c.ecx = c.esp + 0x308u;  // 004DEE62 lea ecx, [esp+0x308]
            Push(c, c.ecx);  // 004DEE69 push ecx
            c.ecx = c.ebp;  // 004DEE6A mov ecx, ebp
            W32(c.esp + 0x18Cu, 0x3453EC23u);  // 004DEE6C mov dword ptr [esp+0x18C], 0x3453EC23
            W32(c.esp + 0x190u, c.ebx);  // 004DEE77 mov [esp+0x190], ebx
            CallAt(c, 0x004608A0, 0x004DEE83);  // 004DEE7E call 0x004608A0
            c.eax = R32(c.eax);  // 004DEE83 mov eax, [eax]
            W32(c.esp + 0x34u, c.eax);  // 004DEE85 mov [esp+0x34], eax
        }
        c.ebp = R32(c.eax + 0xCu);  // 004DEE89 mov ebp, [eax+0x0C]
        LoadSS(c, 0, R32(0x922EB8u));  // 004DEE8C movss xmm0, dword ptr [0x00922EB8]
        c.edx = c.esp + 0x324u;  // 004DEE94 lea edx, [esp+0x324]
        Push(c, c.edx);  // 004DEE9B push edx
        c.eax = c.esp + 0x118u;  // 004DEE9C lea eax, [esp+0x118]
        Push(c, c.eax);  // 004DEEA3 push eax
        Push(c, c.esi);  // 004DEEA4 push esi
        W32(c.esp + 0x120u, c.xmm[0].u[0]);  // 004DEEA5 movss [esp+0x120], xmm0
        W32(c.esp + 0x124u, c.xmm[0].u[0]);  // 004DEEAE movss [esp+0x124], xmm0
        W32(c.esp + 0x128u, c.xmm[0].u[0]);  // 004DEEB7 movss [esp+0x128], xmm0
        CallAt(c, R32(0x922620u), 0x004DEEC6);  // 004DEEC0 call [0x00922620]
        c.ecx = R32(c.esp + 0x120u);  // 004DEEC6 mov ecx, [esp+0x120]
        c.edx = R32(c.esp + 0x124u);  // 004DEECD mov edx, [esp+0x124]
        LoadSS(c, 0, R32(0x922EB8u));  // 004DEED4 movss xmm0, dword ptr [0x00922EB8]
        c.eax = R32(c.esp + 0x128u);  // 004DEEDC mov eax, [esp+0x128]
        W32(c.esp + 0x288u, c.ecx);  // 004DEEE3 mov [esp+0x288], ecx
        c.ecx = c.esp + 0x330u;  // 004DEEEA lea ecx, [esp+0x330]
        W32(c.esp + 0x28Cu, c.edx);  // 004DEEF1 mov [esp+0x28C], edx
        Push(c, c.ecx);  // 004DEEF8 push ecx
        c.edx = c.esp + 0x7Cu;  // 004DEEF9 lea edx, [esp+0x7C]
        Push(c, c.edx);  // 004DEEFD push edx
        Push(c, c.esi);  // 004DEEFE push esi
        W32(c.esp + 0x29Cu, c.eax);  // 004DEEFF mov [esp+0x29C], eax
        W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 004DEF06 movss [esp+0x84], xmm0
        W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 004DEF0F movss [esp+0x88], xmm0
        W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 004DEF18 movss [esp+0x8C], xmm0
        CallAt(c, R32(0x92261Cu), 0x004DEF27);  // 004DEF21 call [0x0092261C]
        c.eax = R32(c.esp + 0x84u);  // 004DEF27 mov eax, [esp+0x84]
        c.ecx = R32(c.esp + 0x88u);  // 004DEF2E mov ecx, [esp+0x88]
        c.edx = R32(c.esp + 0x8Cu);  // 004DEF35 mov edx, [esp+0x8C]
        Push(c, c.ebp);  // 004DEF3C push ebp
        W32(c.esp + 0x1F0u, c.eax);  // 004DEF3D mov [esp+0x1F0], eax
        c.eax = c.esp + 0x298u;  // 004DEF44 lea eax, [esp+0x298]
        Push(c, c.eax);  // 004DEF4B push eax
        W32(c.esp + 0x1F8u, c.ecx);  // 004DEF4C mov [esp+0x1F8], ecx
        c.ecx = c.esp + 0x1F4u;  // 004DEF53 lea ecx, [esp+0x1F4]
        Push(c, c.ecx);  // 004DEF5A push ecx
        Push(c, 0x54E3B2B6u);  // 004DEF5B push 0x54E3B2B6
        Push(c, c.edi);  // 004DEF60 push edi
        W32(c.esp + 0x208u, c.edx);  // 004DEF61 mov [esp+0x208], edx
        CallAt(c, R32(0x9224C0u), 0x004DEF6E);  // 004DEF68 call [0x009224C0]
        c.esp = c.esp + 0x2Cu;  // 004DEF6E add esp, 0x2C
        c.ecx = c.esp + 0x140u;  // 004DEF71 lea ecx, [esp+0x140]
        W8(c.esp + 0x314u, uint8_t((c.ebx & 0xFF)));  // 004DEF78 mov byte ptr [esp+0x314], bl
        CallAt(c, 0x0011D640, 0x004DEF84);  // 004DEF7F call 0x0011D640
        c.eax = 0x54E3B2B6u;  // 004DEF84 mov eax, 0x54E3B2B6
        Push(c, c.eax);  // 004DEF89 push eax
        Push(c, c.ecx);  // 004DEF8A push ecx
        c.eax = c.esp;  // 004DEF8B mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 004DEF8D mov [esp+0x18], esp
        W32(c.eax, c.edi);  // 004DEF91 mov [eax], edi
        CallAt(c, 0x0011E570, 0x004DEF98);  // 004DEF93 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 004DEF98 add esp, 0x08
        goto loc_004DEDC1;  // 004DEF9B jmp 0x004DEDC1
    }
    c.edx = c.esp + 0x148u;  // 004DEFA0 lea edx, [esp+0x148]
    Push(c, c.edx);  // 004DEFA7 push edx
    CallAt(c, 0x0011A170, 0x004DEFAD);  // 004DEFA8 call 0x0011A170
    Push(c, c.eax);  // 004DEFAD push eax
    c.eax = c.esp + 0x2B4u;  // 004DEFAE lea eax, [esp+0x2B4]
    Push(c, c.eax);  // 004DEFB5 push eax
    W8(c.esp + 0x31Cu, uint8_t(0x2u));  // 004DEFB6 mov byte ptr [esp+0x31C], 0x02
    W32(c.esp + 0x18u, 0x8BD5B2F2u);  // 004DEFBE mov dword ptr [esp+0x18], 0x8BD5B2F2
    CallAt(c, 0x0011D8B0, 0x004DEFCB);  // 004DEFC6 call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004DEFCB mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004DEFD1 add esp, 0x08
    Push(c, c.eax);  // 004DEFD4 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004DEFD5 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004DEFE0);  // 004DEFDB call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004DEFE0 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004DEFE4 push ecx
    c.ebp = c.eax;  // 004DEFE5 mov ebp, eax
    c.edx = c.esp + 0x3Cu;  // 004DEFE7 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 004DEFEB push edx
    c.ecx = c.ebp;  // 004DEFEC mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004DEFF3);  // 004DEFEE call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004DEFF3 mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x38u);  // 004DEFF6 mov eax, [esp+0x38]
    if (c.eax == c.ecx) {  // 004DEFFC jnz 0x004DF02D
        c.eax = c.esp + 0x174u;  // 004DEFFE lea eax, [esp+0x174]
        Push(c, c.eax);  // 004DF005 push eax
        c.ecx = c.esp + 0x2D8u;  // 004DF006 lea ecx, [esp+0x2D8]
        Push(c, c.ecx);  // 004DF00D push ecx
        c.ecx = c.ebp;  // 004DF00E mov ecx, ebp
        W32(c.esp + 0x17Cu, 0x8BD5B2F2u);  // 004DF010 mov dword ptr [esp+0x17C], 0x8BD5B2F2
        W32(c.esp + 0x180u, c.ebx);  // 004DF01B mov [esp+0x180], ebx
        CallAt(c, 0x004608A0, 0x004DF027);  // 004DF022 call 0x004608A0
        c.eax = R32(c.eax);  // 004DF027 mov eax, [eax]
        W32(c.esp + 0x38u, c.eax);  // 004DF029 mov [esp+0x38], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004DF02D mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DF030 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004DF038 lea edx, [esp+0x324]
    Push(c, c.edx);  // 004DF03F push edx
    c.eax = c.esp + 0x40u;  // 004DF040 lea eax, [esp+0x40]
    Push(c, c.eax);  // 004DF044 push eax
    Push(c, c.esi);  // 004DF045 push esi
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 004DF046 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 004DF04C movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 004DF052 movss [esp+0x50], xmm0
    CallAt(c, R32(0x922620u), 0x004DF05E);  // 004DF058 call [0x00922620]
    c.ecx = R32(c.esp + 0x48u);  // 004DF05E mov ecx, [esp+0x48]
    c.edx = R32(c.esp + 0x4Cu);  // 004DF062 mov edx, [esp+0x4C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DF066 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x50u);  // 004DF06E mov eax, [esp+0x50]
    W32(c.esp + 0x240u, c.ecx);  // 004DF072 mov [esp+0x240], ecx
    c.ecx = c.esp + 0x330u;  // 004DF079 lea ecx, [esp+0x330]
    W32(c.esp + 0x244u, c.edx);  // 004DF080 mov [esp+0x244], edx
    Push(c, c.ecx);  // 004DF087 push ecx
    c.edx = c.esp + 0x94u;  // 004DF088 lea edx, [esp+0x94]
    Push(c, c.edx);  // 004DF08F push edx
    Push(c, c.esi);  // 004DF090 push esi
    W32(c.esp + 0x254u, c.eax);  // 004DF091 mov [esp+0x254], eax
    W32(c.esp + 0x9Cu, c.xmm[0].u[0]);  // 004DF098 movss [esp+0x9C], xmm0
    W32(c.esp + 0xA0u, c.xmm[0].u[0]);  // 004DF0A1 movss [esp+0xA0], xmm0
    W32(c.esp + 0xA4u, c.xmm[0].u[0]);  // 004DF0AA movss [esp+0xA4], xmm0
    CallAt(c, R32(0x92261Cu), 0x004DF0B9);  // 004DF0B3 call [0x0092261C]
    c.eax = R32(c.esp + 0x9Cu);  // 004DF0B9 mov eax, [esp+0x9C]
    c.ecx = R32(c.esp + 0xA0u);  // 004DF0C0 mov ecx, [esp+0xA0]
    c.edx = R32(c.esp + 0xA4u);  // 004DF0C7 mov edx, [esp+0xA4]
    Push(c, c.ebp);  // 004DF0CE push ebp
    W32(c.esp + 0x1C0u, c.eax);  // 004DF0CF mov [esp+0x1C0], eax
    c.eax = c.esp + 0x250u;  // 004DF0D6 lea eax, [esp+0x250]
    Push(c, c.eax);  // 004DF0DD push eax
    W32(c.esp + 0x1C8u, c.ecx);  // 004DF0DE mov [esp+0x1C8], ecx
    c.ecx = c.esp + 0x1C4u;  // 004DF0E5 lea ecx, [esp+0x1C4]
    Push(c, c.ecx);  // 004DF0EC push ecx
    Push(c, 0x54E3B2B6u);  // 004DF0ED push 0x54E3B2B6
    Push(c, c.edi);  // 004DF0F2 push edi
    W32(c.esp + 0x1D8u, c.edx);  // 004DF0F3 mov [esp+0x1D8], edx
    CallAt(c, R32(0x9224C0u), 0x004DF100);  // 004DF0FA call [0x009224C0]
    c.ecx = c.esp + 0x174u;  // 004DF100 lea ecx, [esp+0x174]
    goto loc_004DFE8E;  // 004DF107 jmp 0x004DFE8E
loc_004DF110:
    Push(c, c.esi);  // 004DF110 push esi
    CallAt(c, R32(0x922B38u), 0x004DF117);  // 004DF111 call [0x00922B38]
    x87_push(c, double(F(0x83EB94u)));  // 004DF117 fld [0x0083EB94]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 004DF11D fxch st1
    c.esp = c.esp + 0x4u;  // 004DF11F add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 004DF122 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 004DF124 fstp st0
    if (da > db) {  // 004DF126 jbe 0x004DF12F
        c.eax = 0x1u;  // 004DF128 mov eax, 0x01
        goto loc_004DF131;  // 004DF12D jmp 0x004DF131
    }
    c.eax = 0u;  // 004DF12F xor eax, eax
loc_004DF131:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004DF131 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 004DF13C lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004DFD20;  // 004DF140 jnp 0x004DFD20
    Push(c, c.ecx);  // 004DF146 push ecx
    c.eax = c.esp;  // 004DF147 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004DF149 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 004DF14D mov [eax], esi
    CallAt(c, 0x00129400, 0x004DF154);  // 004DF14F call 0x00129400
    c.ecx = R32(c.eax);  // 004DF154 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 004DF156 add esp, 0x04
    if (c.ecx != 0x7151174u) goto loc_004DF64F;  // 004DF15F jnz 0x004DF64F
    c.edx = c.esp + 0x150u;  // 004DF165 lea edx, [esp+0x150]
    Push(c, c.edx);  // 004DF16C push edx
    c.ecx = c.esp + 0x324u;  // 004DF16D lea ecx, [esp+0x324]
    CallAt(c, 0x0011A170, 0x004DF179);  // 004DF174 call 0x0011A170
    Push(c, c.eax);  // 004DF179 push eax
    c.eax = c.esp + 0x2A4u;  // 004DF17A lea eax, [esp+0x2A4]
    Push(c, c.eax);  // 004DF181 push eax
    W8(c.esp + 0x31Cu, uint8_t(0x3u));  // 004DF182 mov byte ptr [esp+0x31C], 0x03
    W32(c.esp + 0x18u, 0x95F5DF60u);  // 004DF18A mov dword ptr [esp+0x18], 0x95F5DF60
    CallAt(c, 0x0011D8B0, 0x004DF197);  // 004DF192 call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004DF197 mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004DF19D add esp, 0x08
    Push(c, c.eax);  // 004DF1A0 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004DF1A1 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004DF1AC);  // 004DF1A7 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004DF1AC lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004DF1B0 push ecx
    c.ebp = c.eax;  // 004DF1B1 mov ebp, eax
    c.edx = c.esp + 0x20u;  // 004DF1B3 lea edx, [esp+0x20]
    Push(c, c.edx);  // 004DF1B7 push edx
    c.ecx = c.ebp;  // 004DF1B8 mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004DF1BF);  // 004DF1BA call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004DF1BF mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x1Cu);  // 004DF1C2 mov eax, [esp+0x1C]
    if (c.eax == c.ecx) {  // 004DF1C8 jnz 0x004DF1F9
        c.eax = c.esp + 0x194u;  // 004DF1CA lea eax, [esp+0x194]
        Push(c, c.eax);  // 004DF1D1 push eax
        c.ecx = c.esp + 0x2E8u;  // 004DF1D2 lea ecx, [esp+0x2E8]
        Push(c, c.ecx);  // 004DF1D9 push ecx
        c.ecx = c.ebp;  // 004DF1DA mov ecx, ebp
        W32(c.esp + 0x19Cu, 0x95F5DF60u);  // 004DF1DC mov dword ptr [esp+0x19C], 0x95F5DF60
        W32(c.esp + 0x1A0u, c.ebx);  // 004DF1E7 mov [esp+0x1A0], ebx
        CallAt(c, 0x004608A0, 0x004DF1F3);  // 004DF1EE call 0x004608A0
        c.eax = R32(c.eax);  // 004DF1F3 mov eax, [eax]
        W32(c.esp + 0x1Cu, c.eax);  // 004DF1F5 mov [esp+0x1C], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004DF1F9 mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DF1FC movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004DF204 lea edx, [esp+0x324]
    Push(c, c.edx);  // 004DF20B push edx
    c.eax = c.esp + 0x100u;  // 004DF20C lea eax, [esp+0x100]
    Push(c, c.eax);  // 004DF213 push eax
    Push(c, c.esi);  // 004DF214 push esi
    W32(c.esp + 0x108u, c.xmm[0].u[0]);  // 004DF215 movss [esp+0x108], xmm0
    W32(c.esp + 0x10Cu, c.xmm[0].u[0]);  // 004DF21E movss [esp+0x10C], xmm0
    W32(c.esp + 0x110u, c.xmm[0].u[0]);  // 004DF227 movss [esp+0x110], xmm0
    CallAt(c, R32(0x922620u), 0x004DF236);  // 004DF230 call [0x00922620]
    c.ecx = R32(c.esp + 0x108u);  // 004DF236 mov ecx, [esp+0x108]
    c.edx = R32(c.esp + 0x10Cu);  // 004DF23D mov edx, [esp+0x10C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DF244 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x110u);  // 004DF24C mov eax, [esp+0x110]
    W32(c.esp + 0x270u, c.ecx);  // 004DF253 mov [esp+0x270], ecx
    c.ecx = c.esp + 0x330u;  // 004DF25A lea ecx, [esp+0x330]
    W32(c.esp + 0x274u, c.edx);  // 004DF261 mov [esp+0x274], edx
    Push(c, c.ecx);  // 004DF268 push ecx
    c.edx = c.esp + 0xACu;  // 004DF269 lea edx, [esp+0xAC]
    Push(c, c.edx);  // 004DF270 push edx
    Push(c, c.esi);  // 004DF271 push esi
    W32(c.esp + 0x284u, c.eax);  // 004DF272 mov [esp+0x284], eax
    W32(c.esp + 0xB4u, c.xmm[0].u[0]);  // 004DF279 movss [esp+0xB4], xmm0
    W32(c.esp + 0xB8u, c.xmm[0].u[0]);  // 004DF282 movss [esp+0xB8], xmm0
    W32(c.esp + 0xBCu, c.xmm[0].u[0]);  // 004DF28B movss [esp+0xBC], xmm0
    CallAt(c, R32(0x92261Cu), 0x004DF29A);  // 004DF294 call [0x0092261C]
    c.eax = R32(c.esp + 0xB4u);  // 004DF29A mov eax, [esp+0xB4]
    c.ecx = R32(c.esp + 0xB8u);  // 004DF2A1 mov ecx, [esp+0xB8]
    c.edx = R32(c.esp + 0xBCu);  // 004DF2A8 mov edx, [esp+0xBC]
    Push(c, c.ebp);  // 004DF2AF push ebp
    W32(c.esp + 0x220u, c.eax);  // 004DF2B0 mov [esp+0x220], eax
    c.eax = c.esp + 0x280u;  // 004DF2B7 lea eax, [esp+0x280]
    Push(c, c.eax);  // 004DF2BE push eax
    W32(c.esp + 0x228u, c.ecx);  // 004DF2BF mov [esp+0x228], ecx
    c.ecx = c.esp + 0x224u;  // 004DF2C6 lea ecx, [esp+0x224]
    Push(c, c.ecx);  // 004DF2CD push ecx
    Push(c, 0x54E3B2B6u);  // 004DF2CE push 0x54E3B2B6
    Push(c, c.edi);  // 004DF2D3 push edi
    W32(c.esp + 0x238u, c.edx);  // 004DF2D4 mov [esp+0x238], edx
    CallAt(c, R32(0x9224C0u), 0x004DF2E1);  // 004DF2DB call [0x009224C0]
    c.ecx = c.esp + 0x17Cu;  // 004DF2E1 lea ecx, [esp+0x17C]
loc_004DF2E8:
    c.esp = c.esp + 0x2Cu;  // 004DF2E8 add esp, 0x2C
    W8(c.esp + 0x314u, uint8_t((c.ebx & 0xFF)));  // 004DF2EB mov byte ptr [esp+0x314], bl
    CallAt(c, 0x0011D640, 0x004DF2F7);  // 004DF2F2 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 004DF2F7 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 004DF2FC push eax
    Push(c, c.ecx);  // 004DF2FD push ecx
    c.eax = c.esp;  // 004DF2FE mov eax, esp
    W32(c.eax, c.edi);  // 004DF300 mov [eax], edi
    W32(c.esp + 0x18u, c.esp);  // 004DF302 mov [esp+0x18], esp
    CallAt(c, 0x0011E570, 0x004DF30B);  // 004DF306 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004DF30B add esp, 0x08
    Push(c, c.ecx);  // 004DF30E push ecx
    c.eax = c.esp;  // 004DF30F mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004DF311 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 004DF315 mov [eax], esi
    CallAt(c, 0x00129400, 0x004DF31C);  // 004DF317 call 0x00129400
    c.ecx = R32(c.eax);  // 004DF31C mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 004DF31E add esp, 0x04
    if (c.ecx != 0x7151174u) goto loc_004DF4EB;  // 004DF327 jnz 0x004DF4EB
    Push(c, c.esi);  // 004DF32D push esi
    CallAt(c, R32(0x922B38u), 0x004DF334);  // 004DF32E call [0x00922B38]
    x87_push(c, double(F(0x83EB94u)));  // 004DF334 fld [0x0083EB94]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 004DF33A fxch st1
    c.esp = c.esp + 0x4u;  // 004DF33C add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 004DF33F fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 004DF341 fstp st0
    if (da > db) {  // 004DF343 jbe 0x004DF34C
        c.eax = 0x1u;  // 004DF345 mov eax, 0x01
        goto loc_004DF34E;  // 004DF34A jmp 0x004DF34E
    }
    c.eax = 0u;  // 004DF34C xor eax, eax
loc_004DF34E:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004DF34E cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 004DF359 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004DF4EB;  // 004DF35D jnp 0x004DF4EB
    c.edx = c.esp + 0x134u;  // 004DF363 lea edx, [esp+0x134]
    Push(c, c.edx);  // 004DF36A push edx
    c.ecx = c.esp + 0x324u;  // 004DF36B lea ecx, [esp+0x324]
    CallAt(c, 0x0011A170, 0x004DF377);  // 004DF372 call 0x0011A170
    Push(c, c.eax);  // 004DF377 push eax
    c.eax = c.esp + 0x2ACu;  // 004DF378 lea eax, [esp+0x2AC]
    Push(c, c.eax);  // 004DF37F push eax
    W8(c.esp + 0x31Cu, uint8_t(0x4u));  // 004DF380 mov byte ptr [esp+0x31C], 0x04
    W32(c.esp + 0x18u, 0x8BA57D74u);  // 004DF388 mov dword ptr [esp+0x18], 0x8BA57D74
    CallAt(c, 0x0011D8B0, 0x004DF395);  // 004DF390 call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004DF395 mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004DF39B add esp, 0x08
    Push(c, c.eax);  // 004DF39E push eax
    c.ecx = c.ecx + 0x19Cu;  // 004DF39F add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004DF3AA);  // 004DF3A5 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004DF3AA lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004DF3AE push ecx
    c.ebp = c.eax;  // 004DF3AF mov ebp, eax
    c.edx = c.esp + 0x30u;  // 004DF3B1 lea edx, [esp+0x30]
    Push(c, c.edx);  // 004DF3B5 push edx
    c.ecx = c.ebp;  // 004DF3B6 mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004DF3BD);  // 004DF3B8 call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004DF3BD mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x2Cu);  // 004DF3C0 mov eax, [esp+0x2C]
    if (c.eax == c.ecx) {  // 004DF3C6 jnz 0x004DF3F7
        c.eax = c.esp + 0x15Cu;  // 004DF3C8 lea eax, [esp+0x15C]
        Push(c, c.eax);  // 004DF3CF push eax
        c.ecx = c.esp + 0x2F8u;  // 004DF3D0 lea ecx, [esp+0x2F8]
        Push(c, c.ecx);  // 004DF3D7 push ecx
        c.ecx = c.ebp;  // 004DF3D8 mov ecx, ebp
        W32(c.esp + 0x164u, 0x8BA57D74u);  // 004DF3DA mov dword ptr [esp+0x164], 0x8BA57D74
        W32(c.esp + 0x168u, c.ebx);  // 004DF3E5 mov [esp+0x168], ebx
        CallAt(c, 0x004608A0, 0x004DF3F1);  // 004DF3EC call 0x004608A0
        c.eax = R32(c.eax);  // 004DF3F1 mov eax, [eax]
        W32(c.esp + 0x2Cu, c.eax);  // 004DF3F3 mov [esp+0x2C], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004DF3F7 mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DF3FA movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004DF402 lea edx, [esp+0x324]
    Push(c, c.edx);  // 004DF409 push edx
    c.eax = c.esp + 0xE8u;  // 004DF40A lea eax, [esp+0xE8]
    Push(c, c.eax);  // 004DF411 push eax
    Push(c, c.esi);  // 004DF412 push esi
    W32(c.esp + 0xF0u, c.xmm[0].u[0]);  // 004DF413 movss [esp+0xF0], xmm0
    W32(c.esp + 0xF4u, c.xmm[0].u[0]);  // 004DF41C movss [esp+0xF4], xmm0
    W32(c.esp + 0xF8u, c.xmm[0].u[0]);  // 004DF425 movss [esp+0xF8], xmm0
    CallAt(c, R32(0x922620u), 0x004DF434);  // 004DF42E call [0x00922620]
    c.ecx = R32(c.esp + 0xF0u);  // 004DF434 mov ecx, [esp+0xF0]
    c.edx = R32(c.esp + 0xF4u);  // 004DF43B mov edx, [esp+0xF4]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DF442 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0xF8u);  // 004DF44A mov eax, [esp+0xF8]
    W32(c.esp + 0x258u, c.ecx);  // 004DF451 mov [esp+0x258], ecx
    c.ecx = c.esp + 0x330u;  // 004DF458 lea ecx, [esp+0x330]
    W32(c.esp + 0x25Cu, c.edx);  // 004DF45F mov [esp+0x25C], edx
    Push(c, c.ecx);  // 004DF466 push ecx
    c.edx = c.esp + 0xC4u;  // 004DF467 lea edx, [esp+0xC4]
    Push(c, c.edx);  // 004DF46E push edx
    Push(c, c.esi);  // 004DF46F push esi
    W32(c.esp + 0x26Cu, c.eax);  // 004DF470 mov [esp+0x26C], eax
    W32(c.esp + 0xCCu, c.xmm[0].u[0]);  // 004DF477 movss [esp+0xCC], xmm0
    W32(c.esp + 0xD0u, c.xmm[0].u[0]);  // 004DF480 movss [esp+0xD0], xmm0
    W32(c.esp + 0xD4u, c.xmm[0].u[0]);  // 004DF489 movss [esp+0xD4], xmm0
    CallAt(c, R32(0x92261Cu), 0x004DF498);  // 004DF492 call [0x0092261C]
    c.eax = R32(c.esp + 0xCCu);  // 004DF498 mov eax, [esp+0xCC]
    c.ecx = R32(c.esp + 0xD0u);  // 004DF49F mov ecx, [esp+0xD0]
    c.edx = R32(c.esp + 0xD4u);  // 004DF4A6 mov edx, [esp+0xD4]
    Push(c, c.ebp);  // 004DF4AD push ebp
    W32(c.esp + 0x238u, c.eax);  // 004DF4AE mov [esp+0x238], eax
    c.eax = c.esp + 0x268u;  // 004DF4B5 lea eax, [esp+0x268]
    Push(c, c.eax);  // 004DF4BC push eax
    W32(c.esp + 0x240u, c.ecx);  // 004DF4BD mov [esp+0x240], ecx
    c.ecx = c.esp + 0x23Cu;  // 004DF4C4 lea ecx, [esp+0x23C]
    Push(c, c.ecx);  // 004DF4CB push ecx
    Push(c, 0x54E3B2B6u);  // 004DF4CC push 0x54E3B2B6
    Push(c, c.edi);  // 004DF4D1 push edi
    W32(c.esp + 0x250u, c.edx);  // 004DF4D2 mov [esp+0x250], edx
    CallAt(c, R32(0x9224C0u), 0x004DF4DF);  // 004DF4D9 call [0x009224C0]
    c.ecx = c.esp + 0x160u;  // 004DF4DF lea ecx, [esp+0x160]
    goto loc_004DF2E8;  // 004DF4E6 jmp 0x004DF2E8
loc_004DF4EB:
    c.edx = c.esp + 0x144u;  // 004DF4EB lea edx, [esp+0x144]
    Push(c, c.edx);  // 004DF4F2 push edx
    c.ecx = c.esp + 0x324u;  // 004DF4F3 lea ecx, [esp+0x324]
    CallAt(c, 0x0011A170, 0x004DF4FF);  // 004DF4FA call 0x0011A170
    Push(c, c.eax);  // 004DF4FF push eax
    c.eax = c.esp + 0x2BCu;  // 004DF500 lea eax, [esp+0x2BC]
    Push(c, c.eax);  // 004DF507 push eax
    W8(c.esp + 0x31Cu, uint8_t(0x5u));  // 004DF508 mov byte ptr [esp+0x31C], 0x05
    W32(c.esp + 0x18u, 0xBEBBF706u);  // 004DF510 mov dword ptr [esp+0x18], 0xBEBBF706
    CallAt(c, 0x0011D8B0, 0x004DF51D);  // 004DF518 call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004DF51D mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004DF523 add esp, 0x08
    Push(c, c.eax);  // 004DF526 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004DF527 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004DF532);  // 004DF52D call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004DF532 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004DF536 push ecx
    c.ebp = c.eax;  // 004DF537 mov ebp, eax
    c.edx = c.esp + 0x28u;  // 004DF539 lea edx, [esp+0x28]
    Push(c, c.edx);  // 004DF53D push edx
    c.ecx = c.ebp;  // 004DF53E mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004DF545);  // 004DF540 call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004DF545 mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x24u);  // 004DF548 mov eax, [esp+0x24]
    if (c.eax == c.ecx) {  // 004DF54E jnz 0x004DF57F
        c.eax = c.esp + 0x16Cu;  // 004DF550 lea eax, [esp+0x16C]
        Push(c, c.eax);  // 004DF557 push eax
        c.ecx = c.esp + 0x2C0u;  // 004DF558 lea ecx, [esp+0x2C0]
        Push(c, c.ecx);  // 004DF55F push ecx
        c.ecx = c.ebp;  // 004DF560 mov ecx, ebp
        W32(c.esp + 0x174u, 0xBEBBF706u);  // 004DF562 mov dword ptr [esp+0x174], 0xBEBBF706
        W32(c.esp + 0x178u, c.ebx);  // 004DF56D mov [esp+0x178], ebx
        CallAt(c, 0x004608A0, 0x004DF579);  // 004DF574 call 0x004608A0
        c.eax = R32(c.eax);  // 004DF579 mov eax, [eax]
        W32(c.esp + 0x24u, c.eax);  // 004DF57B mov [esp+0x24], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004DF57F mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DF582 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004DF58A lea edx, [esp+0x324]
    Push(c, c.edx);  // 004DF591 push edx
    c.eax = c.esp + 0x4Cu;  // 004DF592 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 004DF596 push eax
    Push(c, c.esi);  // 004DF597 push esi
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 004DF598 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 004DF59E movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 004DF5A4 movss [esp+0x5C], xmm0
    CallAt(c, R32(0x922620u), 0x004DF5B0);  // 004DF5AA call [0x00922620]
    c.ecx = R32(c.esp + 0x54u);  // 004DF5B0 mov ecx, [esp+0x54]
    c.edx = R32(c.esp + 0x58u);  // 004DF5B4 mov edx, [esp+0x58]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DF5B8 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x5Cu);  // 004DF5C0 mov eax, [esp+0x5C]
    W32(c.esp + 0x1BCu, c.ecx);  // 004DF5C4 mov [esp+0x1BC], ecx
    c.ecx = c.esp + 0x330u;  // 004DF5CB lea ecx, [esp+0x330]
    W32(c.esp + 0x1C0u, c.edx);  // 004DF5D2 mov [esp+0x1C0], edx
    Push(c, c.ecx);  // 004DF5D9 push ecx
    c.edx = c.esp + 0x70u;  // 004DF5DA lea edx, [esp+0x70]
    Push(c, c.edx);  // 004DF5DE push edx
    Push(c, c.esi);  // 004DF5DF push esi
    W32(c.esp + 0x1D0u, c.eax);  // 004DF5E0 mov [esp+0x1D0], eax
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 004DF5E7 movss [esp+0x78], xmm0
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 004DF5ED movss [esp+0x7C], xmm0
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 004DF5F3 movss [esp+0x80], xmm0
    CallAt(c, R32(0x92261Cu), 0x004DF602);  // 004DF5FC call [0x0092261C]
    c.eax = R32(c.esp + 0x78u);  // 004DF602 mov eax, [esp+0x78]
    c.ecx = R32(c.esp + 0x7Cu);  // 004DF606 mov ecx, [esp+0x7C]
    c.edx = R32(c.esp + 0x80u);  // 004DF60A mov edx, [esp+0x80]
    Push(c, c.ebp);  // 004DF611 push ebp
    W32(c.esp + 0x1E4u, c.eax);  // 004DF612 mov [esp+0x1E4], eax
    c.eax = c.esp + 0x1CCu;  // 004DF619 lea eax, [esp+0x1CC]
    Push(c, c.eax);  // 004DF620 push eax
    W32(c.esp + 0x1ECu, c.ecx);  // 004DF621 mov [esp+0x1EC], ecx
    c.ecx = c.esp + 0x1E8u;  // 004DF628 lea ecx, [esp+0x1E8]
    Push(c, c.ecx);  // 004DF62F push ecx
    Push(c, 0x54E3B2B6u);  // 004DF630 push 0x54E3B2B6
    Push(c, c.edi);  // 004DF635 push edi
    W32(c.esp + 0x1FCu, c.edx);  // 004DF636 mov [esp+0x1FC], edx
    CallAt(c, R32(0x9224C0u), 0x004DF643);  // 004DF63D call [0x009224C0]
    c.ecx = c.esp + 0x170u;  // 004DF643 lea ecx, [esp+0x170]
    goto loc_004DFB74;  // 004DF64A jmp 0x004DFB74
loc_004DF64F:
    Push(c, c.ecx);  // 004DF64F push ecx
    c.eax = c.esp;  // 004DF650 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004DF652 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 004DF656 mov [eax], esi
    CallAt(c, 0x00129400, 0x004DF65D);  // 004DF658 call 0x00129400
    c.ecx = R32(c.eax);  // 004DF65D mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 004DF65F add esp, 0x04
    ua = c.ecx; ub = 0x3798B4u;
    c.ecx = c.esp + 0x320u;  // 004DF668 lea ecx, [esp+0x320]
    if (ua != ub) goto loc_004DFB9F;  // 004DF66F jnz 0x004DFB9F
    c.edx = c.esp + 0x13Cu;  // 004DF675 lea edx, [esp+0x13C]
    Push(c, c.edx);  // 004DF67C push edx
    CallAt(c, 0x0011A170, 0x004DF682);  // 004DF67D call 0x0011A170
    Push(c, c.eax);  // 004DF682 push eax
    c.eax = c.esp + 0x2A0u;  // 004DF683 lea eax, [esp+0x2A0]
    Push(c, c.eax);  // 004DF68A push eax
    W8(c.esp + 0x31Cu, uint8_t(0x6u));  // 004DF68B mov byte ptr [esp+0x31C], 0x06
    W32(c.esp + 0x18u, 0x95F5A760u);  // 004DF693 mov dword ptr [esp+0x18], 0x95F5A760
    CallAt(c, 0x0011D8B0, 0x004DF6A0);  // 004DF69B call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004DF6A0 mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004DF6A6 add esp, 0x08
    Push(c, c.eax);  // 004DF6A9 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004DF6AA add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004DF6B5);  // 004DF6B0 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004DF6B5 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004DF6B9 push ecx
    c.ebp = c.eax;  // 004DF6BA mov ebp, eax
    c.edx = c.esp + 0x18u;  // 004DF6BC lea edx, [esp+0x18]
    Push(c, c.edx);  // 004DF6C0 push edx
    c.ecx = c.ebp;  // 004DF6C1 mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004DF6C8);  // 004DF6C3 call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004DF6C8 mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x14u);  // 004DF6CB mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 004DF6D1 jnz 0x004DF702
        c.eax = c.esp + 0x17Cu;  // 004DF6D3 lea eax, [esp+0x17C]
        Push(c, c.eax);  // 004DF6DA push eax
        c.ecx = c.esp + 0x2D0u;  // 004DF6DB lea ecx, [esp+0x2D0]
        Push(c, c.ecx);  // 004DF6E2 push ecx
        c.ecx = c.ebp;  // 004DF6E3 mov ecx, ebp
        W32(c.esp + 0x184u, 0x95F5A760u);  // 004DF6E5 mov dword ptr [esp+0x184], 0x95F5A760
        W32(c.esp + 0x188u, c.ebx);  // 004DF6F0 mov [esp+0x188], ebx
        CallAt(c, 0x004608A0, 0x004DF6FC);  // 004DF6F7 call 0x004608A0
        c.eax = R32(c.eax);  // 004DF6FC mov eax, [eax]
        W32(c.esp + 0x14u, c.eax);  // 004DF6FE mov [esp+0x14], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004DF702 mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DF705 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004DF70D lea edx, [esp+0x324]
    Push(c, c.edx);  // 004DF714 push edx
    c.eax = c.esp + 0x7Cu;  // 004DF715 lea eax, [esp+0x7C]
    Push(c, c.eax);  // 004DF719 push eax
    Push(c, c.esi);  // 004DF71A push esi
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 004DF71B movss [esp+0x84], xmm0
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 004DF724 movss [esp+0x88], xmm0
    W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 004DF72D movss [esp+0x8C], xmm0
    CallAt(c, R32(0x922620u), 0x004DF73C);  // 004DF736 call [0x00922620]
    c.ecx = R32(c.esp + 0x84u);  // 004DF73C mov ecx, [esp+0x84]
    c.edx = R32(c.esp + 0x88u);  // 004DF743 mov edx, [esp+0x88]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DF74A movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x8Cu);  // 004DF752 mov eax, [esp+0x8C]
    W32(c.esp + 0x1ECu, c.ecx);  // 004DF759 mov [esp+0x1EC], ecx
    c.ecx = c.esp + 0x330u;  // 004DF760 lea ecx, [esp+0x330]
    W32(c.esp + 0x1F0u, c.edx);  // 004DF767 mov [esp+0x1F0], edx
    Push(c, c.ecx);  // 004DF76E push ecx
    c.edx = c.esp + 0xA0u;  // 004DF76F lea edx, [esp+0xA0]
    Push(c, c.edx);  // 004DF776 push edx
    Push(c, c.esi);  // 004DF777 push esi
    W32(c.esp + 0x200u, c.eax);  // 004DF778 mov [esp+0x200], eax
    W32(c.esp + 0xA8u, c.xmm[0].u[0]);  // 004DF77F movss [esp+0xA8], xmm0
    W32(c.esp + 0xACu, c.xmm[0].u[0]);  // 004DF788 movss [esp+0xAC], xmm0
    W32(c.esp + 0xB0u, c.xmm[0].u[0]);  // 004DF791 movss [esp+0xB0], xmm0
    CallAt(c, R32(0x92261Cu), 0x004DF7A0);  // 004DF79A call [0x0092261C]
    c.eax = R32(c.esp + 0xA8u);  // 004DF7A0 mov eax, [esp+0xA8]
    c.ecx = R32(c.esp + 0xACu);  // 004DF7A7 mov ecx, [esp+0xAC]
    c.edx = R32(c.esp + 0xB0u);  // 004DF7AE mov edx, [esp+0xB0]
    Push(c, c.ebp);  // 004DF7B5 push ebp
    W32(c.esp + 0x214u, c.eax);  // 004DF7B6 mov [esp+0x214], eax
    c.eax = c.esp + 0x1FCu;  // 004DF7BD lea eax, [esp+0x1FC]
    Push(c, c.eax);  // 004DF7C4 push eax
    W32(c.esp + 0x21Cu, c.ecx);  // 004DF7C5 mov [esp+0x21C], ecx
    c.ecx = c.esp + 0x218u;  // 004DF7CC lea ecx, [esp+0x218]
    Push(c, c.ecx);  // 004DF7D3 push ecx
    Push(c, 0x54E3B2B6u);  // 004DF7D4 push 0x54E3B2B6
    Push(c, c.edi);  // 004DF7D9 push edi
    W32(c.esp + 0x22Cu, c.edx);  // 004DF7DA mov [esp+0x22C], edx
    CallAt(c, R32(0x9224C0u), 0x004DF7E7);  // 004DF7E1 call [0x009224C0]
    c.ecx = c.esp + 0x168u;  // 004DF7E7 lea ecx, [esp+0x168]
loc_004DF7EE:
    c.esp = c.esp + 0x2Cu;  // 004DF7EE add esp, 0x2C
    W8(c.esp + 0x314u, uint8_t((c.ebx & 0xFF)));  // 004DF7F1 mov byte ptr [esp+0x314], bl
    CallAt(c, 0x0011D640, 0x004DF7FD);  // 004DF7F8 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 004DF7FD mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 004DF802 push eax
    Push(c, c.ecx);  // 004DF803 push ecx
    c.eax = c.esp;  // 004DF804 mov eax, esp
    W32(c.eax, c.edi);  // 004DF806 mov [eax], edi
    W32(c.esp + 0x18u, c.esp);  // 004DF808 mov [esp+0x18], esp
    CallAt(c, 0x0011E570, 0x004DF811);  // 004DF80C call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004DF811 add esp, 0x08
    Push(c, c.ecx);  // 004DF814 push ecx
    c.eax = c.esp;  // 004DF815 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004DF817 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 004DF81B mov [eax], esi
    CallAt(c, 0x00129400, 0x004DF822);  // 004DF81D call 0x00129400
    c.ecx = R32(c.eax);  // 004DF822 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 004DF824 add esp, 0x04
    if (c.ecx != 0x3798B4u) goto loc_004DF9F1;  // 004DF82D jnz 0x004DF9F1
    Push(c, c.esi);  // 004DF833 push esi
    CallAt(c, R32(0x922B38u), 0x004DF83A);  // 004DF834 call [0x00922B38]
    x87_push(c, double(F(0x83EB94u)));  // 004DF83A fld [0x0083EB94]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 004DF840 fxch st1
    c.esp = c.esp + 0x4u;  // 004DF842 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 004DF845 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 004DF847 fstp st0
    if (da > db) {  // 004DF849 jbe 0x004DF852
        c.eax = 0x1u;  // 004DF84B mov eax, 0x01
        goto loc_004DF854;  // 004DF850 jmp 0x004DF854
    }
    c.eax = 0u;  // 004DF852 xor eax, eax
loc_004DF854:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004DF854 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 004DF85F lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004DF9F1;  // 004DF863 jnp 0x004DF9F1
    c.edx = c.esp + 0x14Cu;  // 004DF869 lea edx, [esp+0x14C]
    Push(c, c.edx);  // 004DF870 push edx
    c.ecx = c.esp + 0x324u;  // 004DF871 lea ecx, [esp+0x324]
    CallAt(c, 0x0011A170, 0x004DF87D);  // 004DF878 call 0x0011A170
    Push(c, c.eax);  // 004DF87D push eax
    c.eax = c.esp + 0x2B0u;  // 004DF87E lea eax, [esp+0x2B0]
    Push(c, c.eax);  // 004DF885 push eax
    W8(c.esp + 0x31Cu, uint8_t(0x7u));  // 004DF886 mov byte ptr [esp+0x31C], 0x07
    W32(c.esp + 0x18u, 0x8BA57D6Au);  // 004DF88E mov dword ptr [esp+0x18], 0x8BA57D6A
    CallAt(c, 0x0011D8B0, 0x004DF89B);  // 004DF896 call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004DF89B mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004DF8A1 add esp, 0x08
    Push(c, c.eax);  // 004DF8A4 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004DF8A5 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004DF8B0);  // 004DF8AB call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004DF8B0 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004DF8B4 push ecx
    c.ebp = c.eax;  // 004DF8B5 mov ebp, eax
    c.edx = c.esp + 0x1Cu;  // 004DF8B7 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004DF8BB push edx
    c.ecx = c.ebp;  // 004DF8BC mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004DF8C3);  // 004DF8BE call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004DF8C3 mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x18u);  // 004DF8C6 mov eax, [esp+0x18]
    if (c.eax == c.ecx) {  // 004DF8CC jnz 0x004DF8FD
        c.eax = c.esp + 0x18Cu;  // 004DF8CE lea eax, [esp+0x18C]
        Push(c, c.eax);  // 004DF8D5 push eax
        c.ecx = c.esp + 0x2F0u;  // 004DF8D6 lea ecx, [esp+0x2F0]
        Push(c, c.ecx);  // 004DF8DD push ecx
        c.ecx = c.ebp;  // 004DF8DE mov ecx, ebp
        W32(c.esp + 0x194u, 0x8BA57D6Au);  // 004DF8E0 mov dword ptr [esp+0x194], 0x8BA57D6A
        W32(c.esp + 0x198u, c.ebx);  // 004DF8EB mov [esp+0x198], ebx
        CallAt(c, 0x004608A0, 0x004DF8F7);  // 004DF8F2 call 0x004608A0
        c.eax = R32(c.eax);  // 004DF8F7 mov eax, [eax]
        W32(c.esp + 0x18u, c.eax);  // 004DF8F9 mov [esp+0x18], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004DF8FD mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DF900 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004DF908 lea edx, [esp+0x324]
    Push(c, c.edx);  // 004DF90F push edx
    c.eax = c.esp + 0xACu;  // 004DF910 lea eax, [esp+0xAC]
    Push(c, c.eax);  // 004DF917 push eax
    Push(c, c.esi);  // 004DF918 push esi
    W32(c.esp + 0xB4u, c.xmm[0].u[0]);  // 004DF919 movss [esp+0xB4], xmm0
    W32(c.esp + 0xB8u, c.xmm[0].u[0]);  // 004DF922 movss [esp+0xB8], xmm0
    W32(c.esp + 0xBCu, c.xmm[0].u[0]);  // 004DF92B movss [esp+0xBC], xmm0
    CallAt(c, R32(0x922620u), 0x004DF93A);  // 004DF934 call [0x00922620]
    c.ecx = R32(c.esp + 0xB4u);  // 004DF93A mov ecx, [esp+0xB4]
    c.edx = R32(c.esp + 0xB8u);  // 004DF941 mov edx, [esp+0xB8]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DF948 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0xBCu);  // 004DF950 mov eax, [esp+0xBC]
    W32(c.esp + 0x21Cu, c.ecx);  // 004DF957 mov [esp+0x21C], ecx
    c.ecx = c.esp + 0x330u;  // 004DF95E lea ecx, [esp+0x330]
    W32(c.esp + 0x220u, c.edx);  // 004DF965 mov [esp+0x220], edx
    Push(c, c.ecx);  // 004DF96C push ecx
    c.edx = c.esp + 0xD0u;  // 004DF96D lea edx, [esp+0xD0]
    Push(c, c.edx);  // 004DF974 push edx
    Push(c, c.esi);  // 004DF975 push esi
    W32(c.esp + 0x230u, c.eax);  // 004DF976 mov [esp+0x230], eax
    W32(c.esp + 0xD8u, c.xmm[0].u[0]);  // 004DF97D movss [esp+0xD8], xmm0
    W32(c.esp + 0xDCu, c.xmm[0].u[0]);  // 004DF986 movss [esp+0xDC], xmm0
    W32(c.esp + 0xE0u, c.xmm[0].u[0]);  // 004DF98F movss [esp+0xE0], xmm0
    CallAt(c, R32(0x92261Cu), 0x004DF99E);  // 004DF998 call [0x0092261C]
    c.eax = R32(c.esp + 0xD8u);  // 004DF99E mov eax, [esp+0xD8]
    c.ecx = R32(c.esp + 0xDCu);  // 004DF9A5 mov ecx, [esp+0xDC]
    c.edx = R32(c.esp + 0xE0u);  // 004DF9AC mov edx, [esp+0xE0]
    Push(c, c.ebp);  // 004DF9B3 push ebp
    W32(c.esp + 0x244u, c.eax);  // 004DF9B4 mov [esp+0x244], eax
    c.eax = c.esp + 0x22Cu;  // 004DF9BB lea eax, [esp+0x22C]
    Push(c, c.eax);  // 004DF9C2 push eax
    W32(c.esp + 0x24Cu, c.ecx);  // 004DF9C3 mov [esp+0x24C], ecx
    c.ecx = c.esp + 0x248u;  // 004DF9CA lea ecx, [esp+0x248]
    Push(c, c.ecx);  // 004DF9D1 push ecx
    Push(c, 0x54E3B2B6u);  // 004DF9D2 push 0x54E3B2B6
    Push(c, c.edi);  // 004DF9D7 push edi
    W32(c.esp + 0x25Cu, c.edx);  // 004DF9D8 mov [esp+0x25C], edx
    CallAt(c, R32(0x9224C0u), 0x004DF9E5);  // 004DF9DF call [0x009224C0]
    c.ecx = c.esp + 0x178u;  // 004DF9E5 lea ecx, [esp+0x178]
    goto loc_004DF7EE;  // 004DF9EC jmp 0x004DF7EE
loc_004DF9F1:
    c.edx = c.esp + 0x130u;  // 004DF9F1 lea edx, [esp+0x130]
    Push(c, c.edx);  // 004DF9F8 push edx
    c.ecx = c.esp + 0x324u;  // 004DF9F9 lea ecx, [esp+0x324]
    CallAt(c, 0x0011A170, 0x004DFA05);  // 004DFA00 call 0x0011A170
    Push(c, c.eax);  // 004DFA05 push eax
    c.eax = c.esp + 0x2A8u;  // 004DFA06 lea eax, [esp+0x2A8]
    Push(c, c.eax);  // 004DFA0D push eax
    W8(c.esp + 0x31Cu, uint8_t(0x8u));  // 004DFA0E mov byte ptr [esp+0x31C], 0x08
    W32(c.esp + 0x18u, 0xBEB4F706u);  // 004DFA16 mov dword ptr [esp+0x18], 0xBEB4F706
    CallAt(c, 0x0011D8B0, 0x004DFA23);  // 004DFA1E call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004DFA23 mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004DFA29 add esp, 0x08
    Push(c, c.eax);  // 004DFA2C push eax
    c.ecx = c.ecx + 0x19Cu;  // 004DFA2D add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004DFA38);  // 004DFA33 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004DFA38 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004DFA3C push ecx
    c.ebp = c.eax;  // 004DFA3D mov ebp, eax
    c.edx = c.esp + 0x24u;  // 004DFA3F lea edx, [esp+0x24]
    Push(c, c.edx);  // 004DFA43 push edx
    c.ecx = c.ebp;  // 004DFA44 mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004DFA4B);  // 004DFA46 call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004DFA4B mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x20u);  // 004DFA4E mov eax, [esp+0x20]
    if (c.eax == c.ecx) {  // 004DFA54 jnz 0x004DFA85
        c.eax = c.esp + 0x19Cu;  // 004DFA56 lea eax, [esp+0x19C]
        Push(c, c.eax);  // 004DFA5D push eax
        c.ecx = c.esp + 0x2E0u;  // 004DFA5E lea ecx, [esp+0x2E0]
        Push(c, c.ecx);  // 004DFA65 push ecx
        c.ecx = c.ebp;  // 004DFA66 mov ecx, ebp
        W32(c.esp + 0x1A4u, 0xBEB4F706u);  // 004DFA68 mov dword ptr [esp+0x1A4], 0xBEB4F706
        W32(c.esp + 0x1A8u, c.ebx);  // 004DFA73 mov [esp+0x1A8], ebx
        CallAt(c, 0x004608A0, 0x004DFA7F);  // 004DFA7A call 0x004608A0
        c.eax = R32(c.eax);  // 004DFA7F mov eax, [eax]
        W32(c.esp + 0x20u, c.eax);  // 004DFA81 mov [esp+0x20], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004DFA85 mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DFA88 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004DFA90 lea edx, [esp+0x324]
    Push(c, c.edx);  // 004DFA97 push edx
    c.eax = c.esp + 0xDCu;  // 004DFA98 lea eax, [esp+0xDC]
    Push(c, c.eax);  // 004DFA9F push eax
    Push(c, c.esi);  // 004DFAA0 push esi
    W32(c.esp + 0xE4u, c.xmm[0].u[0]);  // 004DFAA1 movss [esp+0xE4], xmm0
    W32(c.esp + 0xE8u, c.xmm[0].u[0]);  // 004DFAAA movss [esp+0xE8], xmm0
    W32(c.esp + 0xECu, c.xmm[0].u[0]);  // 004DFAB3 movss [esp+0xEC], xmm0
    CallAt(c, R32(0x922620u), 0x004DFAC2);  // 004DFABC call [0x00922620]
    c.ecx = R32(c.esp + 0xE4u);  // 004DFAC2 mov ecx, [esp+0xE4]
    c.edx = R32(c.esp + 0xE8u);  // 004DFAC9 mov edx, [esp+0xE8]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DFAD0 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0xECu);  // 004DFAD8 mov eax, [esp+0xEC]
    W32(c.esp + 0x24Cu, c.ecx);  // 004DFADF mov [esp+0x24C], ecx
    c.ecx = c.esp + 0x330u;  // 004DFAE6 lea ecx, [esp+0x330]
    W32(c.esp + 0x250u, c.edx);  // 004DFAED mov [esp+0x250], edx
    Push(c, c.ecx);  // 004DFAF4 push ecx
    c.edx = c.esp + 0x100u;  // 004DFAF5 lea edx, [esp+0x100]
    Push(c, c.edx);  // 004DFAFC push edx
    Push(c, c.esi);  // 004DFAFD push esi
    W32(c.esp + 0x260u, c.eax);  // 004DFAFE mov [esp+0x260], eax
    W32(c.esp + 0x108u, c.xmm[0].u[0]);  // 004DFB05 movss [esp+0x108], xmm0
    W32(c.esp + 0x10Cu, c.xmm[0].u[0]);  // 004DFB0E movss [esp+0x10C], xmm0
    W32(c.esp + 0x110u, c.xmm[0].u[0]);  // 004DFB17 movss [esp+0x110], xmm0
    CallAt(c, R32(0x92261Cu), 0x004DFB26);  // 004DFB20 call [0x0092261C]
    c.eax = R32(c.esp + 0x108u);  // 004DFB26 mov eax, [esp+0x108]
    c.ecx = R32(c.esp + 0x10Cu);  // 004DFB2D mov ecx, [esp+0x10C]
    c.edx = R32(c.esp + 0x110u);  // 004DFB34 mov edx, [esp+0x110]
    Push(c, c.ebp);  // 004DFB3B push ebp
    W32(c.esp + 0x274u, c.eax);  // 004DFB3C mov [esp+0x274], eax
    c.eax = c.esp + 0x25Cu;  // 004DFB43 lea eax, [esp+0x25C]
    Push(c, c.eax);  // 004DFB4A push eax
    W32(c.esp + 0x27Cu, c.ecx);  // 004DFB4B mov [esp+0x27C], ecx
    c.ecx = c.esp + 0x278u;  // 004DFB52 lea ecx, [esp+0x278]
    Push(c, c.ecx);  // 004DFB59 push ecx
    Push(c, 0x54E3B2B6u);  // 004DFB5A push 0x54E3B2B6
    Push(c, c.edi);  // 004DFB5F push edi
    W32(c.esp + 0x28Cu, c.edx);  // 004DFB60 mov [esp+0x28C], edx
    CallAt(c, R32(0x9224C0u), 0x004DFB6D);  // 004DFB67 call [0x009224C0]
    c.ecx = c.esp + 0x15Cu;  // 004DFB6D lea ecx, [esp+0x15C]
loc_004DFB74:
    c.esp = c.esp + 0x2Cu;  // 004DFB74 add esp, 0x2C
    W8(c.esp + 0x314u, uint8_t((c.ebx & 0xFF)));  // 004DFB77 mov byte ptr [esp+0x314], bl
    CallAt(c, 0x0011D640, 0x004DFB83);  // 004DFB7E call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 004DFB83 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 004DFB88 push eax
    Push(c, c.ecx);  // 004DFB89 push ecx
    c.eax = c.esp;  // 004DFB8A mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004DFB8C mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 004DFB90 mov [eax], edi
    CallAt(c, 0x0011E570, 0x004DFB97);  // 004DFB92 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004DFB97 add esp, 0x08
    goto loc_004DF110;  // 004DFB9A jmp 0x004DF110
loc_004DFB9F:
    c.edx = c.esp + 0x138u;  // 004DFB9F lea edx, [esp+0x138]
    Push(c, c.edx);  // 004DFBA6 push edx
    CallAt(c, 0x0011A170, 0x004DFBAC);  // 004DFBA7 call 0x0011A170
    Push(c, c.eax);  // 004DFBAC push eax
    c.eax = c.esp + 0x2B8u;  // 004DFBAD lea eax, [esp+0x2B8]
    Push(c, c.eax);  // 004DFBB4 push eax
    W8(c.esp + 0x31Cu, uint8_t(0x9u));  // 004DFBB5 mov byte ptr [esp+0x31C], 0x09
    W32(c.esp + 0x18u, 0x8AA69263u);  // 004DFBBD mov dword ptr [esp+0x18], 0x8AA69263
    CallAt(c, 0x0011D8B0, 0x004DFBCA);  // 004DFBC5 call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004DFBCA mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004DFBD0 add esp, 0x08
    Push(c, c.eax);  // 004DFBD3 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004DFBD4 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004DFBDF);  // 004DFBDA call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004DFBDF lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004DFBE3 push ecx
    c.ebp = c.eax;  // 004DFBE4 mov ebp, eax
    c.edx = c.esp + 0x2Cu;  // 004DFBE6 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 004DFBEA push edx
    c.ecx = c.ebp;  // 004DFBEB mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004DFBF2);  // 004DFBED call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004DFBF2 mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x28u);  // 004DFBF5 mov eax, [esp+0x28]
    if (c.eax == c.ecx) {  // 004DFBFB jnz 0x004DFC2C
        c.eax = c.esp + 0x164u;  // 004DFBFD lea eax, [esp+0x164]
        Push(c, c.eax);  // 004DFC04 push eax
        c.ecx = c.esp + 0x300u;  // 004DFC05 lea ecx, [esp+0x300]
        Push(c, c.ecx);  // 004DFC0C push ecx
        c.ecx = c.ebp;  // 004DFC0D mov ecx, ebp
        W32(c.esp + 0x16Cu, 0x8AA69263u);  // 004DFC0F mov dword ptr [esp+0x16C], 0x8AA69263
        W32(c.esp + 0x170u, c.ebx);  // 004DFC1A mov [esp+0x170], ebx
        CallAt(c, 0x004608A0, 0x004DFC26);  // 004DFC21 call 0x004608A0
        c.eax = R32(c.eax);  // 004DFC26 mov eax, [eax]
        W32(c.esp + 0x28u, c.eax);  // 004DFC28 mov [esp+0x28], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004DFC2C mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DFC2F movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004DFC37 lea edx, [esp+0x324]
    Push(c, c.edx);  // 004DFC3E push edx
    c.eax = c.esp + 0x10Cu;  // 004DFC3F lea eax, [esp+0x10C]
    Push(c, c.eax);  // 004DFC46 push eax
    Push(c, c.esi);  // 004DFC47 push esi
    W32(c.esp + 0x114u, c.xmm[0].u[0]);  // 004DFC48 movss [esp+0x114], xmm0
    W32(c.esp + 0x118u, c.xmm[0].u[0]);  // 004DFC51 movss [esp+0x118], xmm0
    W32(c.esp + 0x11Cu, c.xmm[0].u[0]);  // 004DFC5A movss [esp+0x11C], xmm0
    CallAt(c, R32(0x922620u), 0x004DFC69);  // 004DFC63 call [0x00922620]
    c.ecx = R32(c.esp + 0x114u);  // 004DFC69 mov ecx, [esp+0x114]
    c.edx = R32(c.esp + 0x118u);  // 004DFC70 mov edx, [esp+0x118]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DFC77 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x11Cu);  // 004DFC7F mov eax, [esp+0x11C]
    W32(c.esp + 0x27Cu, c.ecx);  // 004DFC86 mov [esp+0x27C], ecx
    c.ecx = c.esp + 0x330u;  // 004DFC8D lea ecx, [esp+0x330]
    W32(c.esp + 0x280u, c.edx);  // 004DFC94 mov [esp+0x280], edx
    Push(c, c.ecx);  // 004DFC9B push ecx
    c.edx = c.esp + 0x130u;  // 004DFC9C lea edx, [esp+0x130]
    Push(c, c.edx);  // 004DFCA3 push edx
    Push(c, c.esi);  // 004DFCA4 push esi
    W32(c.esp + 0x290u, c.eax);  // 004DFCA5 mov [esp+0x290], eax
    W32(c.esp + 0x138u, c.xmm[0].u[0]);  // 004DFCAC movss [esp+0x138], xmm0
    W32(c.esp + 0x13Cu, c.xmm[0].u[0]);  // 004DFCB5 movss [esp+0x13C], xmm0
    W32(c.esp + 0x140u, c.xmm[0].u[0]);  // 004DFCBE movss [esp+0x140], xmm0
    CallAt(c, R32(0x92261Cu), 0x004DFCCD);  // 004DFCC7 call [0x0092261C]
    c.eax = R32(c.esp + 0x138u);  // 004DFCCD mov eax, [esp+0x138]
    c.ecx = R32(c.esp + 0x13Cu);  // 004DFCD4 mov ecx, [esp+0x13C]
    c.edx = R32(c.esp + 0x140u);  // 004DFCDB mov edx, [esp+0x140]
    Push(c, c.ebp);  // 004DFCE2 push ebp
    W32(c.esp + 0x2A4u, c.eax);  // 004DFCE3 mov [esp+0x2A4], eax
    c.eax = c.esp + 0x28Cu;  // 004DFCEA lea eax, [esp+0x28C]
    Push(c, c.eax);  // 004DFCF1 push eax
    W32(c.esp + 0x2ACu, c.ecx);  // 004DFCF2 mov [esp+0x2AC], ecx
    c.ecx = c.esp + 0x2A8u;  // 004DFCF9 lea ecx, [esp+0x2A8]
    Push(c, c.ecx);  // 004DFD00 push ecx
    Push(c, 0x54E3B2B6u);  // 004DFD01 push 0x54E3B2B6
    Push(c, c.edi);  // 004DFD06 push edi
    W32(c.esp + 0x2BCu, c.edx);  // 004DFD07 mov [esp+0x2BC], edx
    CallAt(c, R32(0x9224C0u), 0x004DFD14);  // 004DFD0E call [0x009224C0]
    c.ecx = c.esp + 0x164u;  // 004DFD14 lea ecx, [esp+0x164]
    goto loc_004DFB74;  // 004DFD1B jmp 0x004DFB74
loc_004DFD20:
    c.edx = c.esp + 0x12Cu;  // 004DFD20 lea edx, [esp+0x12C]
    Push(c, c.edx);  // 004DFD27 push edx
    c.ecx = c.esp + 0x324u;  // 004DFD28 lea ecx, [esp+0x324]
    CallAt(c, 0x0011A170, 0x004DFD34);  // 004DFD2F call 0x0011A170
    Push(c, c.eax);  // 004DFD34 push eax
    c.eax = c.esp + 0x29Cu;  // 004DFD35 lea eax, [esp+0x29C]
    Push(c, c.eax);  // 004DFD3C push eax
    W8(c.esp + 0x31Cu, uint8_t(0xAu));  // 004DFD3D mov byte ptr [esp+0x31C], 0x0A
    W32(c.esp + 0x18u, 0x345EAC56u);  // 004DFD45 mov dword ptr [esp+0x18], 0x345EAC56
    CallAt(c, 0x0011D8B0, 0x004DFD52);  // 004DFD4D call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004DFD52 mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004DFD58 add esp, 0x08
    Push(c, c.eax);  // 004DFD5B push eax
    c.ecx = c.ecx + 0x19Cu;  // 004DFD5C add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004DFD67);  // 004DFD62 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004DFD67 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004DFD6B push ecx
    c.ebp = c.eax;  // 004DFD6C mov ebp, eax
    c.edx = c.esp + 0x34u;  // 004DFD6E lea edx, [esp+0x34]
    Push(c, c.edx);  // 004DFD72 push edx
    c.ecx = c.ebp;  // 004DFD73 mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004DFD7A);  // 004DFD75 call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004DFD7A mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x30u);  // 004DFD7D mov eax, [esp+0x30]
    if (c.eax == c.ecx) {  // 004DFD83 jnz 0x004DFDB4
        c.eax = c.esp + 0x154u;  // 004DFD85 lea eax, [esp+0x154]
        Push(c, c.eax);  // 004DFD8C push eax
        c.ecx = c.esp + 0x2C8u;  // 004DFD8D lea ecx, [esp+0x2C8]
        Push(c, c.ecx);  // 004DFD94 push ecx
        c.ecx = c.ebp;  // 004DFD95 mov ecx, ebp
        W32(c.esp + 0x15Cu, 0x345EAC56u);  // 004DFD97 mov dword ptr [esp+0x15C], 0x345EAC56
        W32(c.esp + 0x160u, c.ebx);  // 004DFDA2 mov [esp+0x160], ebx
        CallAt(c, 0x004608A0, 0x004DFDAE);  // 004DFDA9 call 0x004608A0
        c.eax = R32(c.eax);  // 004DFDAE mov eax, [eax]
        W32(c.esp + 0x30u, c.eax);  // 004DFDB0 mov [esp+0x30], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004DFDB4 mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DFDB7 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004DFDBF lea edx, [esp+0x324]
    Push(c, c.edx);  // 004DFDC6 push edx
    c.eax = c.esp + 0xD0u;  // 004DFDC7 lea eax, [esp+0xD0]
    Push(c, c.eax);  // 004DFDCE push eax
    Push(c, c.esi);  // 004DFDCF push esi
    W32(c.esp + 0xD8u, c.xmm[0].u[0]);  // 004DFDD0 movss [esp+0xD8], xmm0
    W32(c.esp + 0xDCu, c.xmm[0].u[0]);  // 004DFDD9 movss [esp+0xDC], xmm0
    W32(c.esp + 0xE0u, c.xmm[0].u[0]);  // 004DFDE2 movss [esp+0xE0], xmm0
    CallAt(c, R32(0x922620u), 0x004DFDF1);  // 004DFDEB call [0x00922620]
    c.ecx = R32(c.esp + 0xD8u);  // 004DFDF1 mov ecx, [esp+0xD8]
    c.edx = R32(c.esp + 0xDCu);  // 004DFDF8 mov edx, [esp+0xDC]
    LoadSS(c, 0, R32(0x922EB8u));  // 004DFDFF movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0xE0u);  // 004DFE07 mov eax, [esp+0xE0]
    W32(c.esp + 0x1F8u, c.ecx);  // 004DFE0E mov [esp+0x1F8], ecx
    c.ecx = c.esp + 0x330u;  // 004DFE15 lea ecx, [esp+0x330]
    W32(c.esp + 0x1FCu, c.edx);  // 004DFE1C mov [esp+0x1FC], edx
    Push(c, c.ecx);  // 004DFE23 push ecx
    c.edx = c.esp + 0x64u;  // 004DFE24 lea edx, [esp+0x64]
    Push(c, c.edx);  // 004DFE28 push edx
    Push(c, c.esi);  // 004DFE29 push esi
    W32(c.esp + 0x20Cu, c.eax);  // 004DFE2A mov [esp+0x20C], eax
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 004DFE31 movss [esp+0x6C], xmm0
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 004DFE37 movss [esp+0x70], xmm0
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 004DFE3D movss [esp+0x74], xmm0
    CallAt(c, R32(0x92261Cu), 0x004DFE49);  // 004DFE43 call [0x0092261C]
    c.eax = R32(c.esp + 0x6Cu);  // 004DFE49 mov eax, [esp+0x6C]
    c.ecx = R32(c.esp + 0x70u);  // 004DFE4D mov ecx, [esp+0x70]
    c.edx = R32(c.esp + 0x74u);  // 004DFE51 mov edx, [esp+0x74]
    Push(c, c.ebp);  // 004DFE55 push ebp
    W32(c.esp + 0x1D8u, c.eax);  // 004DFE56 mov [esp+0x1D8], eax
    c.eax = c.esp + 0x208u;  // 004DFE5D lea eax, [esp+0x208]
    Push(c, c.eax);  // 004DFE64 push eax
    W32(c.esp + 0x1E0u, c.ecx);  // 004DFE65 mov [esp+0x1E0], ecx
    c.ecx = c.esp + 0x1DCu;  // 004DFE6C lea ecx, [esp+0x1DC]
    Push(c, c.ecx);  // 004DFE73 push ecx
    Push(c, 0x54E3B2B6u);  // 004DFE74 push 0x54E3B2B6
    Push(c, c.edi);  // 004DFE79 push edi
    W32(c.esp + 0x1F0u, c.edx);  // 004DFE7A mov [esp+0x1F0], edx
    CallAt(c, R32(0x9224C0u), 0x004DFE87);  // 004DFE81 call [0x009224C0]
    c.ecx = c.esp + 0x158u;  // 004DFE87 lea ecx, [esp+0x158]
loc_004DFE8E:
    c.esp = c.esp + 0x2Cu;  // 004DFE8E add esp, 0x2C
    W8(c.esp + 0x314u, uint8_t((c.ebx & 0xFF)));  // 004DFE91 mov byte ptr [esp+0x314], bl
    CallAt(c, 0x0011D640, 0x004DFE9D);  // 004DFE98 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 004DFE9D mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 004DFEA2 push eax
    Push(c, c.ecx);  // 004DFEA3 push ecx
    c.eax = c.esp;  // 004DFEA4 mov eax, esp
    W32(c.eax, c.edi);  // 004DFEA6 mov [eax], edi
    W32(c.esp + 0x18u, c.esp);  // 004DFEA8 mov [esp+0x18], esp
    CallAt(c, 0x0011E570, 0x004DFEB1);  // 004DFEAC call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004DFEB1 add esp, 0x08
loc_004DFEB4:
    Push(c, 0x3D4CCCCDu);  // 004DFEB4 push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x004DFEBE);  // 004DFEB9 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004DFEBE add esp, 0x04
    goto loc_004DED70;  // 004DFEC1 jmp 0x004DED70
}

// BroLvl_tunisia_WaitTillLoop_4E5004 (004E5004): a piece of FUN_004decb0 (+0xB4); the texts tag_driver; calls ScriptString_Equals, ScrHandle_GetString2C40, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, ScriptString_Release, Scr_WaitTill, ScrField_Default_59CB9DD1, Scr_Wait; the script interface's 0x922B38, 0x922620, 0x92261C, 0x9224C0; a loop; no return of its own (runs on or jumps on) (the same code as BroLvl_tunisia_WaitTillLoop_4DED64, 0x004DED64, of TUNISIA)
void BroLvl_tunisia_WaitTillLoop_4E5004(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    goto loc_004E5010;  // 004E5004 jmp 0x004E5010
loc_004E5010:
    c.ecx = c.esp + 0x324u;  // 004E5010 lea ecx, [esp+0x324]
    Push(c, 0x7F5C28u);  // 004E5017 push 0x7F5C28
    Push(c, c.ecx);  // 004E501C push ecx
    CallAt(c, 0x0011D7C0, 0x004E5022);  // 004E501D call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004E5022 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_004E6154;  // 004E5027 jz 0x004E6154
    Push(c, c.esi);  // 004E502D push esi
    CallAt(c, R32(0x922B38u), 0x004E5034);  // 004E502E call [0x00922B38]
    x87_push(c, double(F(0x83EB94u)));  // 004E5034 fld [0x0083EB94]
    c.esp = c.esp + 0x4u;  // 004E503A add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 004E503D fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 004E503F fstp st0
    if (da > db) {  // 004E5041 jbe 0x004E504A
        c.eax = 0x1u;  // 004E5043 mov eax, 0x01
        goto loc_004E504C;  // 004E5048 jmp 0x004E504C
    }
    c.eax = 0u;  // 004E504A xor eax, eax
loc_004E504C:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004E504C cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 004E5057 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004E53B0;  // 004E505B jnp 0x004E53B0
loc_004E5061:
    Push(c, c.esi);  // 004E5061 push esi
    CallAt(c, R32(0x922B38u), 0x004E5068);  // 004E5062 call [0x00922B38]
    x87_push(c, double(F(0x83EB94u)));  // 004E5068 fld [0x0083EB94]
    c.esp = c.esp + 0x4u;  // 004E506E add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 004E5071 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 004E5073 fstp st0
    if (da > db) {  // 004E5075 jbe 0x004E507E
        c.eax = 0x1u;  // 004E5077 mov eax, 0x01
        goto loc_004E5080;  // 004E507C jmp 0x004E5080
    }
    c.eax = 0u;  // 004E507E xor eax, eax
loc_004E5080:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004E5080 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 004E508B lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.ecx = c.esp + 0x320u;  // 004E508F lea ecx, [esp+0x320]
    if (EvenParity(ua & ub)) {  // 004E5096 jnp 0x004E5240
        c.edx = c.esp + 0x140u;  // 004E509C lea edx, [esp+0x140]
        Push(c, c.edx);  // 004E50A3 push edx
        CallAt(c, 0x0011A170, 0x004E50A9);  // 004E50A4 call 0x0011A170
        Push(c, c.eax);  // 004E50A9 push eax
        c.eax = c.esp + 0x298u;  // 004E50AA lea eax, [esp+0x298]
        Push(c, c.eax);  // 004E50B1 push eax
        W8(c.esp + 0x31Cu, uint8_t(0x1u));  // 004E50B2 mov byte ptr [esp+0x31C], 0x01
        W32(c.esp + 0x18u, 0x3453EC23u);  // 004E50BA mov dword ptr [esp+0x18], 0x3453EC23
        CallAt(c, 0x0011D8B0, 0x004E50C7);  // 004E50C2 call 0x0011D8B0
        c.ecx = R32(0x921D6Cu);  // 004E50C7 mov ecx, [0x00921D6C]
        c.esp = c.esp + 0x8u;  // 004E50CD add esp, 0x08
        Push(c, c.eax);  // 004E50D0 push eax
        c.ecx = c.ecx + 0x19Cu;  // 004E50D1 add ecx, 0x19C
        CallAt(c, 0x004641E0, 0x004E50DC);  // 004E50D7 call 0x004641E0
        c.ecx = c.esp + 0x10u;  // 004E50DC lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 004E50E0 push ecx
        c.ebp = c.eax;  // 004E50E1 mov ebp, eax
        c.edx = c.esp + 0x38u;  // 004E50E3 lea edx, [esp+0x38]
        Push(c, c.edx);  // 004E50E7 push edx
        c.ecx = c.ebp;  // 004E50E8 mov ecx, ebp
        CallAt(c, 0x0045E6D0, 0x004E50EF);  // 004E50EA call 0x0045E6D0
        c.ecx = R32(c.ebp + 0x8u);  // 004E50EF mov ecx, [ebp+0x08]
        c.eax = R32(c.esp + 0x34u);  // 004E50F2 mov eax, [esp+0x34]
        if (c.eax == c.ecx) {  // 004E50F8 jnz 0x004E5129
            c.eax = c.esp + 0x184u;  // 004E50FA lea eax, [esp+0x184]
            Push(c, c.eax);  // 004E5101 push eax
            c.ecx = c.esp + 0x308u;  // 004E5102 lea ecx, [esp+0x308]
            Push(c, c.ecx);  // 004E5109 push ecx
            c.ecx = c.ebp;  // 004E510A mov ecx, ebp
            W32(c.esp + 0x18Cu, 0x3453EC23u);  // 004E510C mov dword ptr [esp+0x18C], 0x3453EC23
            W32(c.esp + 0x190u, c.ebx);  // 004E5117 mov [esp+0x190], ebx
            CallAt(c, 0x004608A0, 0x004E5123);  // 004E511E call 0x004608A0
            c.eax = R32(c.eax);  // 004E5123 mov eax, [eax]
            W32(c.esp + 0x34u, c.eax);  // 004E5125 mov [esp+0x34], eax
        }
        c.ebp = R32(c.eax + 0xCu);  // 004E5129 mov ebp, [eax+0x0C]
        LoadSS(c, 0, R32(0x922EB8u));  // 004E512C movss xmm0, dword ptr [0x00922EB8]
        c.edx = c.esp + 0x324u;  // 004E5134 lea edx, [esp+0x324]
        Push(c, c.edx);  // 004E513B push edx
        c.eax = c.esp + 0x118u;  // 004E513C lea eax, [esp+0x118]
        Push(c, c.eax);  // 004E5143 push eax
        Push(c, c.esi);  // 004E5144 push esi
        W32(c.esp + 0x120u, c.xmm[0].u[0]);  // 004E5145 movss [esp+0x120], xmm0
        W32(c.esp + 0x124u, c.xmm[0].u[0]);  // 004E514E movss [esp+0x124], xmm0
        W32(c.esp + 0x128u, c.xmm[0].u[0]);  // 004E5157 movss [esp+0x128], xmm0
        CallAt(c, R32(0x922620u), 0x004E5166);  // 004E5160 call [0x00922620]
        c.ecx = R32(c.esp + 0x120u);  // 004E5166 mov ecx, [esp+0x120]
        c.edx = R32(c.esp + 0x124u);  // 004E516D mov edx, [esp+0x124]
        LoadSS(c, 0, R32(0x922EB8u));  // 004E5174 movss xmm0, dword ptr [0x00922EB8]
        c.eax = R32(c.esp + 0x128u);  // 004E517C mov eax, [esp+0x128]
        W32(c.esp + 0x288u, c.ecx);  // 004E5183 mov [esp+0x288], ecx
        c.ecx = c.esp + 0x330u;  // 004E518A lea ecx, [esp+0x330]
        W32(c.esp + 0x28Cu, c.edx);  // 004E5191 mov [esp+0x28C], edx
        Push(c, c.ecx);  // 004E5198 push ecx
        c.edx = c.esp + 0x7Cu;  // 004E5199 lea edx, [esp+0x7C]
        Push(c, c.edx);  // 004E519D push edx
        Push(c, c.esi);  // 004E519E push esi
        W32(c.esp + 0x29Cu, c.eax);  // 004E519F mov [esp+0x29C], eax
        W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 004E51A6 movss [esp+0x84], xmm0
        W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 004E51AF movss [esp+0x88], xmm0
        W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 004E51B8 movss [esp+0x8C], xmm0
        CallAt(c, R32(0x92261Cu), 0x004E51C7);  // 004E51C1 call [0x0092261C]
        c.eax = R32(c.esp + 0x84u);  // 004E51C7 mov eax, [esp+0x84]
        c.ecx = R32(c.esp + 0x88u);  // 004E51CE mov ecx, [esp+0x88]
        c.edx = R32(c.esp + 0x8Cu);  // 004E51D5 mov edx, [esp+0x8C]
        Push(c, c.ebp);  // 004E51DC push ebp
        W32(c.esp + 0x1F0u, c.eax);  // 004E51DD mov [esp+0x1F0], eax
        c.eax = c.esp + 0x298u;  // 004E51E4 lea eax, [esp+0x298]
        Push(c, c.eax);  // 004E51EB push eax
        W32(c.esp + 0x1F8u, c.ecx);  // 004E51EC mov [esp+0x1F8], ecx
        c.ecx = c.esp + 0x1F4u;  // 004E51F3 lea ecx, [esp+0x1F4]
        Push(c, c.ecx);  // 004E51FA push ecx
        Push(c, 0x54E3B2B6u);  // 004E51FB push 0x54E3B2B6
        Push(c, c.edi);  // 004E5200 push edi
        W32(c.esp + 0x208u, c.edx);  // 004E5201 mov [esp+0x208], edx
        CallAt(c, R32(0x9224C0u), 0x004E520E);  // 004E5208 call [0x009224C0]
        c.esp = c.esp + 0x2Cu;  // 004E520E add esp, 0x2C
        c.ecx = c.esp + 0x140u;  // 004E5211 lea ecx, [esp+0x140]
        W8(c.esp + 0x314u, uint8_t((c.ebx & 0xFF)));  // 004E5218 mov byte ptr [esp+0x314], bl
        CallAt(c, 0x0011D640, 0x004E5224);  // 004E521F call 0x0011D640
        c.eax = 0x54E3B2B6u;  // 004E5224 mov eax, 0x54E3B2B6
        Push(c, c.eax);  // 004E5229 push eax
        Push(c, c.ecx);  // 004E522A push ecx
        c.eax = c.esp;  // 004E522B mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 004E522D mov [esp+0x18], esp
        W32(c.eax, c.edi);  // 004E5231 mov [eax], edi
        CallAt(c, 0x0011E570, 0x004E5238);  // 004E5233 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 004E5238 add esp, 0x08
        goto loc_004E5061;  // 004E523B jmp 0x004E5061
    }
    c.edx = c.esp + 0x148u;  // 004E5240 lea edx, [esp+0x148]
    Push(c, c.edx);  // 004E5247 push edx
    CallAt(c, 0x0011A170, 0x004E524D);  // 004E5248 call 0x0011A170
    Push(c, c.eax);  // 004E524D push eax
    c.eax = c.esp + 0x2B4u;  // 004E524E lea eax, [esp+0x2B4]
    Push(c, c.eax);  // 004E5255 push eax
    W8(c.esp + 0x31Cu, uint8_t(0x2u));  // 004E5256 mov byte ptr [esp+0x31C], 0x02
    W32(c.esp + 0x18u, 0x8BD5B2F2u);  // 004E525E mov dword ptr [esp+0x18], 0x8BD5B2F2
    CallAt(c, 0x0011D8B0, 0x004E526B);  // 004E5266 call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004E526B mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004E5271 add esp, 0x08
    Push(c, c.eax);  // 004E5274 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E5275 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004E5280);  // 004E527B call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E5280 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E5284 push ecx
    c.ebp = c.eax;  // 004E5285 mov ebp, eax
    c.edx = c.esp + 0x3Cu;  // 004E5287 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 004E528B push edx
    c.ecx = c.ebp;  // 004E528C mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004E5293);  // 004E528E call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004E5293 mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x38u);  // 004E5296 mov eax, [esp+0x38]
    if (c.eax == c.ecx) {  // 004E529C jnz 0x004E52CD
        c.eax = c.esp + 0x174u;  // 004E529E lea eax, [esp+0x174]
        Push(c, c.eax);  // 004E52A5 push eax
        c.ecx = c.esp + 0x2D8u;  // 004E52A6 lea ecx, [esp+0x2D8]
        Push(c, c.ecx);  // 004E52AD push ecx
        c.ecx = c.ebp;  // 004E52AE mov ecx, ebp
        W32(c.esp + 0x17Cu, 0x8BD5B2F2u);  // 004E52B0 mov dword ptr [esp+0x17C], 0x8BD5B2F2
        W32(c.esp + 0x180u, c.ebx);  // 004E52BB mov [esp+0x180], ebx
        CallAt(c, 0x004608A0, 0x004E52C7);  // 004E52C2 call 0x004608A0
        c.eax = R32(c.eax);  // 004E52C7 mov eax, [eax]
        W32(c.esp + 0x38u, c.eax);  // 004E52C9 mov [esp+0x38], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004E52CD mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E52D0 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004E52D8 lea edx, [esp+0x324]
    Push(c, c.edx);  // 004E52DF push edx
    c.eax = c.esp + 0x40u;  // 004E52E0 lea eax, [esp+0x40]
    Push(c, c.eax);  // 004E52E4 push eax
    Push(c, c.esi);  // 004E52E5 push esi
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 004E52E6 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 004E52EC movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 004E52F2 movss [esp+0x50], xmm0
    CallAt(c, R32(0x922620u), 0x004E52FE);  // 004E52F8 call [0x00922620]
    c.ecx = R32(c.esp + 0x48u);  // 004E52FE mov ecx, [esp+0x48]
    c.edx = R32(c.esp + 0x4Cu);  // 004E5302 mov edx, [esp+0x4C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E5306 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x50u);  // 004E530E mov eax, [esp+0x50]
    W32(c.esp + 0x240u, c.ecx);  // 004E5312 mov [esp+0x240], ecx
    c.ecx = c.esp + 0x330u;  // 004E5319 lea ecx, [esp+0x330]
    W32(c.esp + 0x244u, c.edx);  // 004E5320 mov [esp+0x244], edx
    Push(c, c.ecx);  // 004E5327 push ecx
    c.edx = c.esp + 0x94u;  // 004E5328 lea edx, [esp+0x94]
    Push(c, c.edx);  // 004E532F push edx
    Push(c, c.esi);  // 004E5330 push esi
    W32(c.esp + 0x254u, c.eax);  // 004E5331 mov [esp+0x254], eax
    W32(c.esp + 0x9Cu, c.xmm[0].u[0]);  // 004E5338 movss [esp+0x9C], xmm0
    W32(c.esp + 0xA0u, c.xmm[0].u[0]);  // 004E5341 movss [esp+0xA0], xmm0
    W32(c.esp + 0xA4u, c.xmm[0].u[0]);  // 004E534A movss [esp+0xA4], xmm0
    CallAt(c, R32(0x92261Cu), 0x004E5359);  // 004E5353 call [0x0092261C]
    c.eax = R32(c.esp + 0x9Cu);  // 004E5359 mov eax, [esp+0x9C]
    c.ecx = R32(c.esp + 0xA0u);  // 004E5360 mov ecx, [esp+0xA0]
    c.edx = R32(c.esp + 0xA4u);  // 004E5367 mov edx, [esp+0xA4]
    Push(c, c.ebp);  // 004E536E push ebp
    W32(c.esp + 0x1C0u, c.eax);  // 004E536F mov [esp+0x1C0], eax
    c.eax = c.esp + 0x250u;  // 004E5376 lea eax, [esp+0x250]
    Push(c, c.eax);  // 004E537D push eax
    W32(c.esp + 0x1C8u, c.ecx);  // 004E537E mov [esp+0x1C8], ecx
    c.ecx = c.esp + 0x1C4u;  // 004E5385 lea ecx, [esp+0x1C4]
    Push(c, c.ecx);  // 004E538C push ecx
    Push(c, 0x54E3B2B6u);  // 004E538D push 0x54E3B2B6
    Push(c, c.edi);  // 004E5392 push edi
    W32(c.esp + 0x1D8u, c.edx);  // 004E5393 mov [esp+0x1D8], edx
    CallAt(c, R32(0x9224C0u), 0x004E53A0);  // 004E539A call [0x009224C0]
    c.ecx = c.esp + 0x174u;  // 004E53A0 lea ecx, [esp+0x174]
    goto loc_004E612E;  // 004E53A7 jmp 0x004E612E
loc_004E53B0:
    Push(c, c.esi);  // 004E53B0 push esi
    CallAt(c, R32(0x922B38u), 0x004E53B7);  // 004E53B1 call [0x00922B38]
    x87_push(c, double(F(0x83EB94u)));  // 004E53B7 fld [0x0083EB94]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 004E53BD fxch st1
    c.esp = c.esp + 0x4u;  // 004E53BF add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 004E53C2 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 004E53C4 fstp st0
    if (da > db) {  // 004E53C6 jbe 0x004E53CF
        c.eax = 0x1u;  // 004E53C8 mov eax, 0x01
        goto loc_004E53D1;  // 004E53CD jmp 0x004E53D1
    }
    c.eax = 0u;  // 004E53CF xor eax, eax
loc_004E53D1:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004E53D1 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 004E53DC lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004E5FC0;  // 004E53E0 jnp 0x004E5FC0
    Push(c, c.ecx);  // 004E53E6 push ecx
    c.eax = c.esp;  // 004E53E7 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004E53E9 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 004E53ED mov [eax], esi
    CallAt(c, 0x00129400, 0x004E53F4);  // 004E53EF call 0x00129400
    c.ecx = R32(c.eax);  // 004E53F4 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 004E53F6 add esp, 0x04
    if (c.ecx != 0x7151174u) goto loc_004E58EF;  // 004E53FF jnz 0x004E58EF
    c.edx = c.esp + 0x150u;  // 004E5405 lea edx, [esp+0x150]
    Push(c, c.edx);  // 004E540C push edx
    c.ecx = c.esp + 0x324u;  // 004E540D lea ecx, [esp+0x324]
    CallAt(c, 0x0011A170, 0x004E5419);  // 004E5414 call 0x0011A170
    Push(c, c.eax);  // 004E5419 push eax
    c.eax = c.esp + 0x2A4u;  // 004E541A lea eax, [esp+0x2A4]
    Push(c, c.eax);  // 004E5421 push eax
    W8(c.esp + 0x31Cu, uint8_t(0x3u));  // 004E5422 mov byte ptr [esp+0x31C], 0x03
    W32(c.esp + 0x18u, 0x95F5DF60u);  // 004E542A mov dword ptr [esp+0x18], 0x95F5DF60
    CallAt(c, 0x0011D8B0, 0x004E5437);  // 004E5432 call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004E5437 mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004E543D add esp, 0x08
    Push(c, c.eax);  // 004E5440 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E5441 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004E544C);  // 004E5447 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E544C lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E5450 push ecx
    c.ebp = c.eax;  // 004E5451 mov ebp, eax
    c.edx = c.esp + 0x20u;  // 004E5453 lea edx, [esp+0x20]
    Push(c, c.edx);  // 004E5457 push edx
    c.ecx = c.ebp;  // 004E5458 mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004E545F);  // 004E545A call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004E545F mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x1Cu);  // 004E5462 mov eax, [esp+0x1C]
    if (c.eax == c.ecx) {  // 004E5468 jnz 0x004E5499
        c.eax = c.esp + 0x194u;  // 004E546A lea eax, [esp+0x194]
        Push(c, c.eax);  // 004E5471 push eax
        c.ecx = c.esp + 0x2E8u;  // 004E5472 lea ecx, [esp+0x2E8]
        Push(c, c.ecx);  // 004E5479 push ecx
        c.ecx = c.ebp;  // 004E547A mov ecx, ebp
        W32(c.esp + 0x19Cu, 0x95F5DF60u);  // 004E547C mov dword ptr [esp+0x19C], 0x95F5DF60
        W32(c.esp + 0x1A0u, c.ebx);  // 004E5487 mov [esp+0x1A0], ebx
        CallAt(c, 0x004608A0, 0x004E5493);  // 004E548E call 0x004608A0
        c.eax = R32(c.eax);  // 004E5493 mov eax, [eax]
        W32(c.esp + 0x1Cu, c.eax);  // 004E5495 mov [esp+0x1C], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004E5499 mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E549C movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004E54A4 lea edx, [esp+0x324]
    Push(c, c.edx);  // 004E54AB push edx
    c.eax = c.esp + 0x100u;  // 004E54AC lea eax, [esp+0x100]
    Push(c, c.eax);  // 004E54B3 push eax
    Push(c, c.esi);  // 004E54B4 push esi
    W32(c.esp + 0x108u, c.xmm[0].u[0]);  // 004E54B5 movss [esp+0x108], xmm0
    W32(c.esp + 0x10Cu, c.xmm[0].u[0]);  // 004E54BE movss [esp+0x10C], xmm0
    W32(c.esp + 0x110u, c.xmm[0].u[0]);  // 004E54C7 movss [esp+0x110], xmm0
    CallAt(c, R32(0x922620u), 0x004E54D6);  // 004E54D0 call [0x00922620]
    c.ecx = R32(c.esp + 0x108u);  // 004E54D6 mov ecx, [esp+0x108]
    c.edx = R32(c.esp + 0x10Cu);  // 004E54DD mov edx, [esp+0x10C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E54E4 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x110u);  // 004E54EC mov eax, [esp+0x110]
    W32(c.esp + 0x270u, c.ecx);  // 004E54F3 mov [esp+0x270], ecx
    c.ecx = c.esp + 0x330u;  // 004E54FA lea ecx, [esp+0x330]
    W32(c.esp + 0x274u, c.edx);  // 004E5501 mov [esp+0x274], edx
    Push(c, c.ecx);  // 004E5508 push ecx
    c.edx = c.esp + 0xACu;  // 004E5509 lea edx, [esp+0xAC]
    Push(c, c.edx);  // 004E5510 push edx
    Push(c, c.esi);  // 004E5511 push esi
    W32(c.esp + 0x284u, c.eax);  // 004E5512 mov [esp+0x284], eax
    W32(c.esp + 0xB4u, c.xmm[0].u[0]);  // 004E5519 movss [esp+0xB4], xmm0
    W32(c.esp + 0xB8u, c.xmm[0].u[0]);  // 004E5522 movss [esp+0xB8], xmm0
    W32(c.esp + 0xBCu, c.xmm[0].u[0]);  // 004E552B movss [esp+0xBC], xmm0
    CallAt(c, R32(0x92261Cu), 0x004E553A);  // 004E5534 call [0x0092261C]
    c.eax = R32(c.esp + 0xB4u);  // 004E553A mov eax, [esp+0xB4]
    c.ecx = R32(c.esp + 0xB8u);  // 004E5541 mov ecx, [esp+0xB8]
    c.edx = R32(c.esp + 0xBCu);  // 004E5548 mov edx, [esp+0xBC]
    Push(c, c.ebp);  // 004E554F push ebp
    W32(c.esp + 0x220u, c.eax);  // 004E5550 mov [esp+0x220], eax
    c.eax = c.esp + 0x280u;  // 004E5557 lea eax, [esp+0x280]
    Push(c, c.eax);  // 004E555E push eax
    W32(c.esp + 0x228u, c.ecx);  // 004E555F mov [esp+0x228], ecx
    c.ecx = c.esp + 0x224u;  // 004E5566 lea ecx, [esp+0x224]
    Push(c, c.ecx);  // 004E556D push ecx
    Push(c, 0x54E3B2B6u);  // 004E556E push 0x54E3B2B6
    Push(c, c.edi);  // 004E5573 push edi
    W32(c.esp + 0x238u, c.edx);  // 004E5574 mov [esp+0x238], edx
    CallAt(c, R32(0x9224C0u), 0x004E5581);  // 004E557B call [0x009224C0]
    c.ecx = c.esp + 0x17Cu;  // 004E5581 lea ecx, [esp+0x17C]
loc_004E5588:
    c.esp = c.esp + 0x2Cu;  // 004E5588 add esp, 0x2C
    W8(c.esp + 0x314u, uint8_t((c.ebx & 0xFF)));  // 004E558B mov byte ptr [esp+0x314], bl
    CallAt(c, 0x0011D640, 0x004E5597);  // 004E5592 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 004E5597 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 004E559C push eax
    Push(c, c.ecx);  // 004E559D push ecx
    c.eax = c.esp;  // 004E559E mov eax, esp
    W32(c.eax, c.edi);  // 004E55A0 mov [eax], edi
    W32(c.esp + 0x18u, c.esp);  // 004E55A2 mov [esp+0x18], esp
    CallAt(c, 0x0011E570, 0x004E55AB);  // 004E55A6 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004E55AB add esp, 0x08
    Push(c, c.ecx);  // 004E55AE push ecx
    c.eax = c.esp;  // 004E55AF mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004E55B1 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 004E55B5 mov [eax], esi
    CallAt(c, 0x00129400, 0x004E55BC);  // 004E55B7 call 0x00129400
    c.ecx = R32(c.eax);  // 004E55BC mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 004E55BE add esp, 0x04
    if (c.ecx != 0x7151174u) goto loc_004E578B;  // 004E55C7 jnz 0x004E578B
    Push(c, c.esi);  // 004E55CD push esi
    CallAt(c, R32(0x922B38u), 0x004E55D4);  // 004E55CE call [0x00922B38]
    x87_push(c, double(F(0x83EB94u)));  // 004E55D4 fld [0x0083EB94]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 004E55DA fxch st1
    c.esp = c.esp + 0x4u;  // 004E55DC add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 004E55DF fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 004E55E1 fstp st0
    if (da > db) {  // 004E55E3 jbe 0x004E55EC
        c.eax = 0x1u;  // 004E55E5 mov eax, 0x01
        goto loc_004E55EE;  // 004E55EA jmp 0x004E55EE
    }
    c.eax = 0u;  // 004E55EC xor eax, eax
loc_004E55EE:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004E55EE cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 004E55F9 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004E578B;  // 004E55FD jnp 0x004E578B
    c.edx = c.esp + 0x134u;  // 004E5603 lea edx, [esp+0x134]
    Push(c, c.edx);  // 004E560A push edx
    c.ecx = c.esp + 0x324u;  // 004E560B lea ecx, [esp+0x324]
    CallAt(c, 0x0011A170, 0x004E5617);  // 004E5612 call 0x0011A170
    Push(c, c.eax);  // 004E5617 push eax
    c.eax = c.esp + 0x2ACu;  // 004E5618 lea eax, [esp+0x2AC]
    Push(c, c.eax);  // 004E561F push eax
    W8(c.esp + 0x31Cu, uint8_t(0x4u));  // 004E5620 mov byte ptr [esp+0x31C], 0x04
    W32(c.esp + 0x18u, 0x8BA57D74u);  // 004E5628 mov dword ptr [esp+0x18], 0x8BA57D74
    CallAt(c, 0x0011D8B0, 0x004E5635);  // 004E5630 call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004E5635 mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004E563B add esp, 0x08
    Push(c, c.eax);  // 004E563E push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E563F add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004E564A);  // 004E5645 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E564A lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E564E push ecx
    c.ebp = c.eax;  // 004E564F mov ebp, eax
    c.edx = c.esp + 0x30u;  // 004E5651 lea edx, [esp+0x30]
    Push(c, c.edx);  // 004E5655 push edx
    c.ecx = c.ebp;  // 004E5656 mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004E565D);  // 004E5658 call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004E565D mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x2Cu);  // 004E5660 mov eax, [esp+0x2C]
    if (c.eax == c.ecx) {  // 004E5666 jnz 0x004E5697
        c.eax = c.esp + 0x15Cu;  // 004E5668 lea eax, [esp+0x15C]
        Push(c, c.eax);  // 004E566F push eax
        c.ecx = c.esp + 0x2F8u;  // 004E5670 lea ecx, [esp+0x2F8]
        Push(c, c.ecx);  // 004E5677 push ecx
        c.ecx = c.ebp;  // 004E5678 mov ecx, ebp
        W32(c.esp + 0x164u, 0x8BA57D74u);  // 004E567A mov dword ptr [esp+0x164], 0x8BA57D74
        W32(c.esp + 0x168u, c.ebx);  // 004E5685 mov [esp+0x168], ebx
        CallAt(c, 0x004608A0, 0x004E5691);  // 004E568C call 0x004608A0
        c.eax = R32(c.eax);  // 004E5691 mov eax, [eax]
        W32(c.esp + 0x2Cu, c.eax);  // 004E5693 mov [esp+0x2C], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004E5697 mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E569A movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004E56A2 lea edx, [esp+0x324]
    Push(c, c.edx);  // 004E56A9 push edx
    c.eax = c.esp + 0xE8u;  // 004E56AA lea eax, [esp+0xE8]
    Push(c, c.eax);  // 004E56B1 push eax
    Push(c, c.esi);  // 004E56B2 push esi
    W32(c.esp + 0xF0u, c.xmm[0].u[0]);  // 004E56B3 movss [esp+0xF0], xmm0
    W32(c.esp + 0xF4u, c.xmm[0].u[0]);  // 004E56BC movss [esp+0xF4], xmm0
    W32(c.esp + 0xF8u, c.xmm[0].u[0]);  // 004E56C5 movss [esp+0xF8], xmm0
    CallAt(c, R32(0x922620u), 0x004E56D4);  // 004E56CE call [0x00922620]
    c.ecx = R32(c.esp + 0xF0u);  // 004E56D4 mov ecx, [esp+0xF0]
    c.edx = R32(c.esp + 0xF4u);  // 004E56DB mov edx, [esp+0xF4]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E56E2 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0xF8u);  // 004E56EA mov eax, [esp+0xF8]
    W32(c.esp + 0x258u, c.ecx);  // 004E56F1 mov [esp+0x258], ecx
    c.ecx = c.esp + 0x330u;  // 004E56F8 lea ecx, [esp+0x330]
    W32(c.esp + 0x25Cu, c.edx);  // 004E56FF mov [esp+0x25C], edx
    Push(c, c.ecx);  // 004E5706 push ecx
    c.edx = c.esp + 0xC4u;  // 004E5707 lea edx, [esp+0xC4]
    Push(c, c.edx);  // 004E570E push edx
    Push(c, c.esi);  // 004E570F push esi
    W32(c.esp + 0x26Cu, c.eax);  // 004E5710 mov [esp+0x26C], eax
    W32(c.esp + 0xCCu, c.xmm[0].u[0]);  // 004E5717 movss [esp+0xCC], xmm0
    W32(c.esp + 0xD0u, c.xmm[0].u[0]);  // 004E5720 movss [esp+0xD0], xmm0
    W32(c.esp + 0xD4u, c.xmm[0].u[0]);  // 004E5729 movss [esp+0xD4], xmm0
    CallAt(c, R32(0x92261Cu), 0x004E5738);  // 004E5732 call [0x0092261C]
    c.eax = R32(c.esp + 0xCCu);  // 004E5738 mov eax, [esp+0xCC]
    c.ecx = R32(c.esp + 0xD0u);  // 004E573F mov ecx, [esp+0xD0]
    c.edx = R32(c.esp + 0xD4u);  // 004E5746 mov edx, [esp+0xD4]
    Push(c, c.ebp);  // 004E574D push ebp
    W32(c.esp + 0x238u, c.eax);  // 004E574E mov [esp+0x238], eax
    c.eax = c.esp + 0x268u;  // 004E5755 lea eax, [esp+0x268]
    Push(c, c.eax);  // 004E575C push eax
    W32(c.esp + 0x240u, c.ecx);  // 004E575D mov [esp+0x240], ecx
    c.ecx = c.esp + 0x23Cu;  // 004E5764 lea ecx, [esp+0x23C]
    Push(c, c.ecx);  // 004E576B push ecx
    Push(c, 0x54E3B2B6u);  // 004E576C push 0x54E3B2B6
    Push(c, c.edi);  // 004E5771 push edi
    W32(c.esp + 0x250u, c.edx);  // 004E5772 mov [esp+0x250], edx
    CallAt(c, R32(0x9224C0u), 0x004E577F);  // 004E5779 call [0x009224C0]
    c.ecx = c.esp + 0x160u;  // 004E577F lea ecx, [esp+0x160]
    goto loc_004E5588;  // 004E5786 jmp 0x004E5588
loc_004E578B:
    c.edx = c.esp + 0x144u;  // 004E578B lea edx, [esp+0x144]
    Push(c, c.edx);  // 004E5792 push edx
    c.ecx = c.esp + 0x324u;  // 004E5793 lea ecx, [esp+0x324]
    CallAt(c, 0x0011A170, 0x004E579F);  // 004E579A call 0x0011A170
    Push(c, c.eax);  // 004E579F push eax
    c.eax = c.esp + 0x2BCu;  // 004E57A0 lea eax, [esp+0x2BC]
    Push(c, c.eax);  // 004E57A7 push eax
    W8(c.esp + 0x31Cu, uint8_t(0x5u));  // 004E57A8 mov byte ptr [esp+0x31C], 0x05
    W32(c.esp + 0x18u, 0xBEBBF706u);  // 004E57B0 mov dword ptr [esp+0x18], 0xBEBBF706
    CallAt(c, 0x0011D8B0, 0x004E57BD);  // 004E57B8 call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004E57BD mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004E57C3 add esp, 0x08
    Push(c, c.eax);  // 004E57C6 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E57C7 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004E57D2);  // 004E57CD call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E57D2 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E57D6 push ecx
    c.ebp = c.eax;  // 004E57D7 mov ebp, eax
    c.edx = c.esp + 0x28u;  // 004E57D9 lea edx, [esp+0x28]
    Push(c, c.edx);  // 004E57DD push edx
    c.ecx = c.ebp;  // 004E57DE mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004E57E5);  // 004E57E0 call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004E57E5 mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x24u);  // 004E57E8 mov eax, [esp+0x24]
    if (c.eax == c.ecx) {  // 004E57EE jnz 0x004E581F
        c.eax = c.esp + 0x16Cu;  // 004E57F0 lea eax, [esp+0x16C]
        Push(c, c.eax);  // 004E57F7 push eax
        c.ecx = c.esp + 0x2C0u;  // 004E57F8 lea ecx, [esp+0x2C0]
        Push(c, c.ecx);  // 004E57FF push ecx
        c.ecx = c.ebp;  // 004E5800 mov ecx, ebp
        W32(c.esp + 0x174u, 0xBEBBF706u);  // 004E5802 mov dword ptr [esp+0x174], 0xBEBBF706
        W32(c.esp + 0x178u, c.ebx);  // 004E580D mov [esp+0x178], ebx
        CallAt(c, 0x004608A0, 0x004E5819);  // 004E5814 call 0x004608A0
        c.eax = R32(c.eax);  // 004E5819 mov eax, [eax]
        W32(c.esp + 0x24u, c.eax);  // 004E581B mov [esp+0x24], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004E581F mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E5822 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004E582A lea edx, [esp+0x324]
    Push(c, c.edx);  // 004E5831 push edx
    c.eax = c.esp + 0x4Cu;  // 004E5832 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 004E5836 push eax
    Push(c, c.esi);  // 004E5837 push esi
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 004E5838 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 004E583E movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 004E5844 movss [esp+0x5C], xmm0
    CallAt(c, R32(0x922620u), 0x004E5850);  // 004E584A call [0x00922620]
    c.ecx = R32(c.esp + 0x54u);  // 004E5850 mov ecx, [esp+0x54]
    c.edx = R32(c.esp + 0x58u);  // 004E5854 mov edx, [esp+0x58]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E5858 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x5Cu);  // 004E5860 mov eax, [esp+0x5C]
    W32(c.esp + 0x1BCu, c.ecx);  // 004E5864 mov [esp+0x1BC], ecx
    c.ecx = c.esp + 0x330u;  // 004E586B lea ecx, [esp+0x330]
    W32(c.esp + 0x1C0u, c.edx);  // 004E5872 mov [esp+0x1C0], edx
    Push(c, c.ecx);  // 004E5879 push ecx
    c.edx = c.esp + 0x70u;  // 004E587A lea edx, [esp+0x70]
    Push(c, c.edx);  // 004E587E push edx
    Push(c, c.esi);  // 004E587F push esi
    W32(c.esp + 0x1D0u, c.eax);  // 004E5880 mov [esp+0x1D0], eax
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 004E5887 movss [esp+0x78], xmm0
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 004E588D movss [esp+0x7C], xmm0
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 004E5893 movss [esp+0x80], xmm0
    CallAt(c, R32(0x92261Cu), 0x004E58A2);  // 004E589C call [0x0092261C]
    c.eax = R32(c.esp + 0x78u);  // 004E58A2 mov eax, [esp+0x78]
    c.ecx = R32(c.esp + 0x7Cu);  // 004E58A6 mov ecx, [esp+0x7C]
    c.edx = R32(c.esp + 0x80u);  // 004E58AA mov edx, [esp+0x80]
    Push(c, c.ebp);  // 004E58B1 push ebp
    W32(c.esp + 0x1E4u, c.eax);  // 004E58B2 mov [esp+0x1E4], eax
    c.eax = c.esp + 0x1CCu;  // 004E58B9 lea eax, [esp+0x1CC]
    Push(c, c.eax);  // 004E58C0 push eax
    W32(c.esp + 0x1ECu, c.ecx);  // 004E58C1 mov [esp+0x1EC], ecx
    c.ecx = c.esp + 0x1E8u;  // 004E58C8 lea ecx, [esp+0x1E8]
    Push(c, c.ecx);  // 004E58CF push ecx
    Push(c, 0x54E3B2B6u);  // 004E58D0 push 0x54E3B2B6
    Push(c, c.edi);  // 004E58D5 push edi
    W32(c.esp + 0x1FCu, c.edx);  // 004E58D6 mov [esp+0x1FC], edx
    CallAt(c, R32(0x9224C0u), 0x004E58E3);  // 004E58DD call [0x009224C0]
    c.ecx = c.esp + 0x170u;  // 004E58E3 lea ecx, [esp+0x170]
    goto loc_004E5E14;  // 004E58EA jmp 0x004E5E14
loc_004E58EF:
    Push(c, c.ecx);  // 004E58EF push ecx
    c.eax = c.esp;  // 004E58F0 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004E58F2 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 004E58F6 mov [eax], esi
    CallAt(c, 0x00129400, 0x004E58FD);  // 004E58F8 call 0x00129400
    c.ecx = R32(c.eax);  // 004E58FD mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 004E58FF add esp, 0x04
    ua = c.ecx; ub = 0x3798B4u;
    c.ecx = c.esp + 0x320u;  // 004E5908 lea ecx, [esp+0x320]
    if (ua != ub) goto loc_004E5E3F;  // 004E590F jnz 0x004E5E3F
    c.edx = c.esp + 0x13Cu;  // 004E5915 lea edx, [esp+0x13C]
    Push(c, c.edx);  // 004E591C push edx
    CallAt(c, 0x0011A170, 0x004E5922);  // 004E591D call 0x0011A170
    Push(c, c.eax);  // 004E5922 push eax
    c.eax = c.esp + 0x2A0u;  // 004E5923 lea eax, [esp+0x2A0]
    Push(c, c.eax);  // 004E592A push eax
    W8(c.esp + 0x31Cu, uint8_t(0x6u));  // 004E592B mov byte ptr [esp+0x31C], 0x06
    W32(c.esp + 0x18u, 0x95F5A760u);  // 004E5933 mov dword ptr [esp+0x18], 0x95F5A760
    CallAt(c, 0x0011D8B0, 0x004E5940);  // 004E593B call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004E5940 mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004E5946 add esp, 0x08
    Push(c, c.eax);  // 004E5949 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E594A add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004E5955);  // 004E5950 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E5955 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E5959 push ecx
    c.ebp = c.eax;  // 004E595A mov ebp, eax
    c.edx = c.esp + 0x18u;  // 004E595C lea edx, [esp+0x18]
    Push(c, c.edx);  // 004E5960 push edx
    c.ecx = c.ebp;  // 004E5961 mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004E5968);  // 004E5963 call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004E5968 mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x14u);  // 004E596B mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 004E5971 jnz 0x004E59A2
        c.eax = c.esp + 0x17Cu;  // 004E5973 lea eax, [esp+0x17C]
        Push(c, c.eax);  // 004E597A push eax
        c.ecx = c.esp + 0x2D0u;  // 004E597B lea ecx, [esp+0x2D0]
        Push(c, c.ecx);  // 004E5982 push ecx
        c.ecx = c.ebp;  // 004E5983 mov ecx, ebp
        W32(c.esp + 0x184u, 0x95F5A760u);  // 004E5985 mov dword ptr [esp+0x184], 0x95F5A760
        W32(c.esp + 0x188u, c.ebx);  // 004E5990 mov [esp+0x188], ebx
        CallAt(c, 0x004608A0, 0x004E599C);  // 004E5997 call 0x004608A0
        c.eax = R32(c.eax);  // 004E599C mov eax, [eax]
        W32(c.esp + 0x14u, c.eax);  // 004E599E mov [esp+0x14], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004E59A2 mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E59A5 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004E59AD lea edx, [esp+0x324]
    Push(c, c.edx);  // 004E59B4 push edx
    c.eax = c.esp + 0x7Cu;  // 004E59B5 lea eax, [esp+0x7C]
    Push(c, c.eax);  // 004E59B9 push eax
    Push(c, c.esi);  // 004E59BA push esi
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 004E59BB movss [esp+0x84], xmm0
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 004E59C4 movss [esp+0x88], xmm0
    W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 004E59CD movss [esp+0x8C], xmm0
    CallAt(c, R32(0x922620u), 0x004E59DC);  // 004E59D6 call [0x00922620]
    c.ecx = R32(c.esp + 0x84u);  // 004E59DC mov ecx, [esp+0x84]
    c.edx = R32(c.esp + 0x88u);  // 004E59E3 mov edx, [esp+0x88]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E59EA movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x8Cu);  // 004E59F2 mov eax, [esp+0x8C]
    W32(c.esp + 0x1ECu, c.ecx);  // 004E59F9 mov [esp+0x1EC], ecx
    c.ecx = c.esp + 0x330u;  // 004E5A00 lea ecx, [esp+0x330]
    W32(c.esp + 0x1F0u, c.edx);  // 004E5A07 mov [esp+0x1F0], edx
    Push(c, c.ecx);  // 004E5A0E push ecx
    c.edx = c.esp + 0xA0u;  // 004E5A0F lea edx, [esp+0xA0]
    Push(c, c.edx);  // 004E5A16 push edx
    Push(c, c.esi);  // 004E5A17 push esi
    W32(c.esp + 0x200u, c.eax);  // 004E5A18 mov [esp+0x200], eax
    W32(c.esp + 0xA8u, c.xmm[0].u[0]);  // 004E5A1F movss [esp+0xA8], xmm0
    W32(c.esp + 0xACu, c.xmm[0].u[0]);  // 004E5A28 movss [esp+0xAC], xmm0
    W32(c.esp + 0xB0u, c.xmm[0].u[0]);  // 004E5A31 movss [esp+0xB0], xmm0
    CallAt(c, R32(0x92261Cu), 0x004E5A40);  // 004E5A3A call [0x0092261C]
    c.eax = R32(c.esp + 0xA8u);  // 004E5A40 mov eax, [esp+0xA8]
    c.ecx = R32(c.esp + 0xACu);  // 004E5A47 mov ecx, [esp+0xAC]
    c.edx = R32(c.esp + 0xB0u);  // 004E5A4E mov edx, [esp+0xB0]
    Push(c, c.ebp);  // 004E5A55 push ebp
    W32(c.esp + 0x214u, c.eax);  // 004E5A56 mov [esp+0x214], eax
    c.eax = c.esp + 0x1FCu;  // 004E5A5D lea eax, [esp+0x1FC]
    Push(c, c.eax);  // 004E5A64 push eax
    W32(c.esp + 0x21Cu, c.ecx);  // 004E5A65 mov [esp+0x21C], ecx
    c.ecx = c.esp + 0x218u;  // 004E5A6C lea ecx, [esp+0x218]
    Push(c, c.ecx);  // 004E5A73 push ecx
    Push(c, 0x54E3B2B6u);  // 004E5A74 push 0x54E3B2B6
    Push(c, c.edi);  // 004E5A79 push edi
    W32(c.esp + 0x22Cu, c.edx);  // 004E5A7A mov [esp+0x22C], edx
    CallAt(c, R32(0x9224C0u), 0x004E5A87);  // 004E5A81 call [0x009224C0]
    c.ecx = c.esp + 0x168u;  // 004E5A87 lea ecx, [esp+0x168]
loc_004E5A8E:
    c.esp = c.esp + 0x2Cu;  // 004E5A8E add esp, 0x2C
    W8(c.esp + 0x314u, uint8_t((c.ebx & 0xFF)));  // 004E5A91 mov byte ptr [esp+0x314], bl
    CallAt(c, 0x0011D640, 0x004E5A9D);  // 004E5A98 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 004E5A9D mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 004E5AA2 push eax
    Push(c, c.ecx);  // 004E5AA3 push ecx
    c.eax = c.esp;  // 004E5AA4 mov eax, esp
    W32(c.eax, c.edi);  // 004E5AA6 mov [eax], edi
    W32(c.esp + 0x18u, c.esp);  // 004E5AA8 mov [esp+0x18], esp
    CallAt(c, 0x0011E570, 0x004E5AB1);  // 004E5AAC call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004E5AB1 add esp, 0x08
    Push(c, c.ecx);  // 004E5AB4 push ecx
    c.eax = c.esp;  // 004E5AB5 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004E5AB7 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 004E5ABB mov [eax], esi
    CallAt(c, 0x00129400, 0x004E5AC2);  // 004E5ABD call 0x00129400
    c.ecx = R32(c.eax);  // 004E5AC2 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 004E5AC4 add esp, 0x04
    if (c.ecx != 0x3798B4u) goto loc_004E5C91;  // 004E5ACD jnz 0x004E5C91
    Push(c, c.esi);  // 004E5AD3 push esi
    CallAt(c, R32(0x922B38u), 0x004E5ADA);  // 004E5AD4 call [0x00922B38]
    x87_push(c, double(F(0x83EB94u)));  // 004E5ADA fld [0x0083EB94]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 004E5AE0 fxch st1
    c.esp = c.esp + 0x4u;  // 004E5AE2 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 004E5AE5 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 004E5AE7 fstp st0
    if (da > db) {  // 004E5AE9 jbe 0x004E5AF2
        c.eax = 0x1u;  // 004E5AEB mov eax, 0x01
        goto loc_004E5AF4;  // 004E5AF0 jmp 0x004E5AF4
    }
    c.eax = 0u;  // 004E5AF2 xor eax, eax
loc_004E5AF4:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004E5AF4 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 004E5AFF lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004E5C91;  // 004E5B03 jnp 0x004E5C91
    c.edx = c.esp + 0x14Cu;  // 004E5B09 lea edx, [esp+0x14C]
    Push(c, c.edx);  // 004E5B10 push edx
    c.ecx = c.esp + 0x324u;  // 004E5B11 lea ecx, [esp+0x324]
    CallAt(c, 0x0011A170, 0x004E5B1D);  // 004E5B18 call 0x0011A170
    Push(c, c.eax);  // 004E5B1D push eax
    c.eax = c.esp + 0x2B0u;  // 004E5B1E lea eax, [esp+0x2B0]
    Push(c, c.eax);  // 004E5B25 push eax
    W8(c.esp + 0x31Cu, uint8_t(0x7u));  // 004E5B26 mov byte ptr [esp+0x31C], 0x07
    W32(c.esp + 0x18u, 0x8BA57D6Au);  // 004E5B2E mov dword ptr [esp+0x18], 0x8BA57D6A
    CallAt(c, 0x0011D8B0, 0x004E5B3B);  // 004E5B36 call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004E5B3B mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004E5B41 add esp, 0x08
    Push(c, c.eax);  // 004E5B44 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E5B45 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004E5B50);  // 004E5B4B call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E5B50 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E5B54 push ecx
    c.ebp = c.eax;  // 004E5B55 mov ebp, eax
    c.edx = c.esp + 0x1Cu;  // 004E5B57 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E5B5B push edx
    c.ecx = c.ebp;  // 004E5B5C mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004E5B63);  // 004E5B5E call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004E5B63 mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x18u);  // 004E5B66 mov eax, [esp+0x18]
    if (c.eax == c.ecx) {  // 004E5B6C jnz 0x004E5B9D
        c.eax = c.esp + 0x18Cu;  // 004E5B6E lea eax, [esp+0x18C]
        Push(c, c.eax);  // 004E5B75 push eax
        c.ecx = c.esp + 0x2F0u;  // 004E5B76 lea ecx, [esp+0x2F0]
        Push(c, c.ecx);  // 004E5B7D push ecx
        c.ecx = c.ebp;  // 004E5B7E mov ecx, ebp
        W32(c.esp + 0x194u, 0x8BA57D6Au);  // 004E5B80 mov dword ptr [esp+0x194], 0x8BA57D6A
        W32(c.esp + 0x198u, c.ebx);  // 004E5B8B mov [esp+0x198], ebx
        CallAt(c, 0x004608A0, 0x004E5B97);  // 004E5B92 call 0x004608A0
        c.eax = R32(c.eax);  // 004E5B97 mov eax, [eax]
        W32(c.esp + 0x18u, c.eax);  // 004E5B99 mov [esp+0x18], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004E5B9D mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E5BA0 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004E5BA8 lea edx, [esp+0x324]
    Push(c, c.edx);  // 004E5BAF push edx
    c.eax = c.esp + 0xACu;  // 004E5BB0 lea eax, [esp+0xAC]
    Push(c, c.eax);  // 004E5BB7 push eax
    Push(c, c.esi);  // 004E5BB8 push esi
    W32(c.esp + 0xB4u, c.xmm[0].u[0]);  // 004E5BB9 movss [esp+0xB4], xmm0
    W32(c.esp + 0xB8u, c.xmm[0].u[0]);  // 004E5BC2 movss [esp+0xB8], xmm0
    W32(c.esp + 0xBCu, c.xmm[0].u[0]);  // 004E5BCB movss [esp+0xBC], xmm0
    CallAt(c, R32(0x922620u), 0x004E5BDA);  // 004E5BD4 call [0x00922620]
    c.ecx = R32(c.esp + 0xB4u);  // 004E5BDA mov ecx, [esp+0xB4]
    c.edx = R32(c.esp + 0xB8u);  // 004E5BE1 mov edx, [esp+0xB8]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E5BE8 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0xBCu);  // 004E5BF0 mov eax, [esp+0xBC]
    W32(c.esp + 0x21Cu, c.ecx);  // 004E5BF7 mov [esp+0x21C], ecx
    c.ecx = c.esp + 0x330u;  // 004E5BFE lea ecx, [esp+0x330]
    W32(c.esp + 0x220u, c.edx);  // 004E5C05 mov [esp+0x220], edx
    Push(c, c.ecx);  // 004E5C0C push ecx
    c.edx = c.esp + 0xD0u;  // 004E5C0D lea edx, [esp+0xD0]
    Push(c, c.edx);  // 004E5C14 push edx
    Push(c, c.esi);  // 004E5C15 push esi
    W32(c.esp + 0x230u, c.eax);  // 004E5C16 mov [esp+0x230], eax
    W32(c.esp + 0xD8u, c.xmm[0].u[0]);  // 004E5C1D movss [esp+0xD8], xmm0
    W32(c.esp + 0xDCu, c.xmm[0].u[0]);  // 004E5C26 movss [esp+0xDC], xmm0
    W32(c.esp + 0xE0u, c.xmm[0].u[0]);  // 004E5C2F movss [esp+0xE0], xmm0
    CallAt(c, R32(0x92261Cu), 0x004E5C3E);  // 004E5C38 call [0x0092261C]
    c.eax = R32(c.esp + 0xD8u);  // 004E5C3E mov eax, [esp+0xD8]
    c.ecx = R32(c.esp + 0xDCu);  // 004E5C45 mov ecx, [esp+0xDC]
    c.edx = R32(c.esp + 0xE0u);  // 004E5C4C mov edx, [esp+0xE0]
    Push(c, c.ebp);  // 004E5C53 push ebp
    W32(c.esp + 0x244u, c.eax);  // 004E5C54 mov [esp+0x244], eax
    c.eax = c.esp + 0x22Cu;  // 004E5C5B lea eax, [esp+0x22C]
    Push(c, c.eax);  // 004E5C62 push eax
    W32(c.esp + 0x24Cu, c.ecx);  // 004E5C63 mov [esp+0x24C], ecx
    c.ecx = c.esp + 0x248u;  // 004E5C6A lea ecx, [esp+0x248]
    Push(c, c.ecx);  // 004E5C71 push ecx
    Push(c, 0x54E3B2B6u);  // 004E5C72 push 0x54E3B2B6
    Push(c, c.edi);  // 004E5C77 push edi
    W32(c.esp + 0x25Cu, c.edx);  // 004E5C78 mov [esp+0x25C], edx
    CallAt(c, R32(0x9224C0u), 0x004E5C85);  // 004E5C7F call [0x009224C0]
    c.ecx = c.esp + 0x178u;  // 004E5C85 lea ecx, [esp+0x178]
    goto loc_004E5A8E;  // 004E5C8C jmp 0x004E5A8E
loc_004E5C91:
    c.edx = c.esp + 0x130u;  // 004E5C91 lea edx, [esp+0x130]
    Push(c, c.edx);  // 004E5C98 push edx
    c.ecx = c.esp + 0x324u;  // 004E5C99 lea ecx, [esp+0x324]
    CallAt(c, 0x0011A170, 0x004E5CA5);  // 004E5CA0 call 0x0011A170
    Push(c, c.eax);  // 004E5CA5 push eax
    c.eax = c.esp + 0x2A8u;  // 004E5CA6 lea eax, [esp+0x2A8]
    Push(c, c.eax);  // 004E5CAD push eax
    W8(c.esp + 0x31Cu, uint8_t(0x8u));  // 004E5CAE mov byte ptr [esp+0x31C], 0x08
    W32(c.esp + 0x18u, 0xBEB4F706u);  // 004E5CB6 mov dword ptr [esp+0x18], 0xBEB4F706
    CallAt(c, 0x0011D8B0, 0x004E5CC3);  // 004E5CBE call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004E5CC3 mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004E5CC9 add esp, 0x08
    Push(c, c.eax);  // 004E5CCC push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E5CCD add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004E5CD8);  // 004E5CD3 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E5CD8 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E5CDC push ecx
    c.ebp = c.eax;  // 004E5CDD mov ebp, eax
    c.edx = c.esp + 0x24u;  // 004E5CDF lea edx, [esp+0x24]
    Push(c, c.edx);  // 004E5CE3 push edx
    c.ecx = c.ebp;  // 004E5CE4 mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004E5CEB);  // 004E5CE6 call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004E5CEB mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x20u);  // 004E5CEE mov eax, [esp+0x20]
    if (c.eax == c.ecx) {  // 004E5CF4 jnz 0x004E5D25
        c.eax = c.esp + 0x19Cu;  // 004E5CF6 lea eax, [esp+0x19C]
        Push(c, c.eax);  // 004E5CFD push eax
        c.ecx = c.esp + 0x2E0u;  // 004E5CFE lea ecx, [esp+0x2E0]
        Push(c, c.ecx);  // 004E5D05 push ecx
        c.ecx = c.ebp;  // 004E5D06 mov ecx, ebp
        W32(c.esp + 0x1A4u, 0xBEB4F706u);  // 004E5D08 mov dword ptr [esp+0x1A4], 0xBEB4F706
        W32(c.esp + 0x1A8u, c.ebx);  // 004E5D13 mov [esp+0x1A8], ebx
        CallAt(c, 0x004608A0, 0x004E5D1F);  // 004E5D1A call 0x004608A0
        c.eax = R32(c.eax);  // 004E5D1F mov eax, [eax]
        W32(c.esp + 0x20u, c.eax);  // 004E5D21 mov [esp+0x20], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004E5D25 mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E5D28 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004E5D30 lea edx, [esp+0x324]
    Push(c, c.edx);  // 004E5D37 push edx
    c.eax = c.esp + 0xDCu;  // 004E5D38 lea eax, [esp+0xDC]
    Push(c, c.eax);  // 004E5D3F push eax
    Push(c, c.esi);  // 004E5D40 push esi
    W32(c.esp + 0xE4u, c.xmm[0].u[0]);  // 004E5D41 movss [esp+0xE4], xmm0
    W32(c.esp + 0xE8u, c.xmm[0].u[0]);  // 004E5D4A movss [esp+0xE8], xmm0
    W32(c.esp + 0xECu, c.xmm[0].u[0]);  // 004E5D53 movss [esp+0xEC], xmm0
    CallAt(c, R32(0x922620u), 0x004E5D62);  // 004E5D5C call [0x00922620]
    c.ecx = R32(c.esp + 0xE4u);  // 004E5D62 mov ecx, [esp+0xE4]
    c.edx = R32(c.esp + 0xE8u);  // 004E5D69 mov edx, [esp+0xE8]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E5D70 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0xECu);  // 004E5D78 mov eax, [esp+0xEC]
    W32(c.esp + 0x24Cu, c.ecx);  // 004E5D7F mov [esp+0x24C], ecx
    c.ecx = c.esp + 0x330u;  // 004E5D86 lea ecx, [esp+0x330]
    W32(c.esp + 0x250u, c.edx);  // 004E5D8D mov [esp+0x250], edx
    Push(c, c.ecx);  // 004E5D94 push ecx
    c.edx = c.esp + 0x100u;  // 004E5D95 lea edx, [esp+0x100]
    Push(c, c.edx);  // 004E5D9C push edx
    Push(c, c.esi);  // 004E5D9D push esi
    W32(c.esp + 0x260u, c.eax);  // 004E5D9E mov [esp+0x260], eax
    W32(c.esp + 0x108u, c.xmm[0].u[0]);  // 004E5DA5 movss [esp+0x108], xmm0
    W32(c.esp + 0x10Cu, c.xmm[0].u[0]);  // 004E5DAE movss [esp+0x10C], xmm0
    W32(c.esp + 0x110u, c.xmm[0].u[0]);  // 004E5DB7 movss [esp+0x110], xmm0
    CallAt(c, R32(0x92261Cu), 0x004E5DC6);  // 004E5DC0 call [0x0092261C]
    c.eax = R32(c.esp + 0x108u);  // 004E5DC6 mov eax, [esp+0x108]
    c.ecx = R32(c.esp + 0x10Cu);  // 004E5DCD mov ecx, [esp+0x10C]
    c.edx = R32(c.esp + 0x110u);  // 004E5DD4 mov edx, [esp+0x110]
    Push(c, c.ebp);  // 004E5DDB push ebp
    W32(c.esp + 0x274u, c.eax);  // 004E5DDC mov [esp+0x274], eax
    c.eax = c.esp + 0x25Cu;  // 004E5DE3 lea eax, [esp+0x25C]
    Push(c, c.eax);  // 004E5DEA push eax
    W32(c.esp + 0x27Cu, c.ecx);  // 004E5DEB mov [esp+0x27C], ecx
    c.ecx = c.esp + 0x278u;  // 004E5DF2 lea ecx, [esp+0x278]
    Push(c, c.ecx);  // 004E5DF9 push ecx
    Push(c, 0x54E3B2B6u);  // 004E5DFA push 0x54E3B2B6
    Push(c, c.edi);  // 004E5DFF push edi
    W32(c.esp + 0x28Cu, c.edx);  // 004E5E00 mov [esp+0x28C], edx
    CallAt(c, R32(0x9224C0u), 0x004E5E0D);  // 004E5E07 call [0x009224C0]
    c.ecx = c.esp + 0x15Cu;  // 004E5E0D lea ecx, [esp+0x15C]
loc_004E5E14:
    c.esp = c.esp + 0x2Cu;  // 004E5E14 add esp, 0x2C
    W8(c.esp + 0x314u, uint8_t((c.ebx & 0xFF)));  // 004E5E17 mov byte ptr [esp+0x314], bl
    CallAt(c, 0x0011D640, 0x004E5E23);  // 004E5E1E call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 004E5E23 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 004E5E28 push eax
    Push(c, c.ecx);  // 004E5E29 push ecx
    c.eax = c.esp;  // 004E5E2A mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004E5E2C mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 004E5E30 mov [eax], edi
    CallAt(c, 0x0011E570, 0x004E5E37);  // 004E5E32 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004E5E37 add esp, 0x08
    goto loc_004E53B0;  // 004E5E3A jmp 0x004E53B0
loc_004E5E3F:
    c.edx = c.esp + 0x138u;  // 004E5E3F lea edx, [esp+0x138]
    Push(c, c.edx);  // 004E5E46 push edx
    CallAt(c, 0x0011A170, 0x004E5E4C);  // 004E5E47 call 0x0011A170
    Push(c, c.eax);  // 004E5E4C push eax
    c.eax = c.esp + 0x2B8u;  // 004E5E4D lea eax, [esp+0x2B8]
    Push(c, c.eax);  // 004E5E54 push eax
    W8(c.esp + 0x31Cu, uint8_t(0x9u));  // 004E5E55 mov byte ptr [esp+0x31C], 0x09
    W32(c.esp + 0x18u, 0x8AA69263u);  // 004E5E5D mov dword ptr [esp+0x18], 0x8AA69263
    CallAt(c, 0x0011D8B0, 0x004E5E6A);  // 004E5E65 call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004E5E6A mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004E5E70 add esp, 0x08
    Push(c, c.eax);  // 004E5E73 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E5E74 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004E5E7F);  // 004E5E7A call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E5E7F lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E5E83 push ecx
    c.ebp = c.eax;  // 004E5E84 mov ebp, eax
    c.edx = c.esp + 0x2Cu;  // 004E5E86 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 004E5E8A push edx
    c.ecx = c.ebp;  // 004E5E8B mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004E5E92);  // 004E5E8D call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004E5E92 mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x28u);  // 004E5E95 mov eax, [esp+0x28]
    if (c.eax == c.ecx) {  // 004E5E9B jnz 0x004E5ECC
        c.eax = c.esp + 0x164u;  // 004E5E9D lea eax, [esp+0x164]
        Push(c, c.eax);  // 004E5EA4 push eax
        c.ecx = c.esp + 0x300u;  // 004E5EA5 lea ecx, [esp+0x300]
        Push(c, c.ecx);  // 004E5EAC push ecx
        c.ecx = c.ebp;  // 004E5EAD mov ecx, ebp
        W32(c.esp + 0x16Cu, 0x8AA69263u);  // 004E5EAF mov dword ptr [esp+0x16C], 0x8AA69263
        W32(c.esp + 0x170u, c.ebx);  // 004E5EBA mov [esp+0x170], ebx
        CallAt(c, 0x004608A0, 0x004E5EC6);  // 004E5EC1 call 0x004608A0
        c.eax = R32(c.eax);  // 004E5EC6 mov eax, [eax]
        W32(c.esp + 0x28u, c.eax);  // 004E5EC8 mov [esp+0x28], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004E5ECC mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E5ECF movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004E5ED7 lea edx, [esp+0x324]
    Push(c, c.edx);  // 004E5EDE push edx
    c.eax = c.esp + 0x10Cu;  // 004E5EDF lea eax, [esp+0x10C]
    Push(c, c.eax);  // 004E5EE6 push eax
    Push(c, c.esi);  // 004E5EE7 push esi
    W32(c.esp + 0x114u, c.xmm[0].u[0]);  // 004E5EE8 movss [esp+0x114], xmm0
    W32(c.esp + 0x118u, c.xmm[0].u[0]);  // 004E5EF1 movss [esp+0x118], xmm0
    W32(c.esp + 0x11Cu, c.xmm[0].u[0]);  // 004E5EFA movss [esp+0x11C], xmm0
    CallAt(c, R32(0x922620u), 0x004E5F09);  // 004E5F03 call [0x00922620]
    c.ecx = R32(c.esp + 0x114u);  // 004E5F09 mov ecx, [esp+0x114]
    c.edx = R32(c.esp + 0x118u);  // 004E5F10 mov edx, [esp+0x118]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E5F17 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x11Cu);  // 004E5F1F mov eax, [esp+0x11C]
    W32(c.esp + 0x27Cu, c.ecx);  // 004E5F26 mov [esp+0x27C], ecx
    c.ecx = c.esp + 0x330u;  // 004E5F2D lea ecx, [esp+0x330]
    W32(c.esp + 0x280u, c.edx);  // 004E5F34 mov [esp+0x280], edx
    Push(c, c.ecx);  // 004E5F3B push ecx
    c.edx = c.esp + 0x130u;  // 004E5F3C lea edx, [esp+0x130]
    Push(c, c.edx);  // 004E5F43 push edx
    Push(c, c.esi);  // 004E5F44 push esi
    W32(c.esp + 0x290u, c.eax);  // 004E5F45 mov [esp+0x290], eax
    W32(c.esp + 0x138u, c.xmm[0].u[0]);  // 004E5F4C movss [esp+0x138], xmm0
    W32(c.esp + 0x13Cu, c.xmm[0].u[0]);  // 004E5F55 movss [esp+0x13C], xmm0
    W32(c.esp + 0x140u, c.xmm[0].u[0]);  // 004E5F5E movss [esp+0x140], xmm0
    CallAt(c, R32(0x92261Cu), 0x004E5F6D);  // 004E5F67 call [0x0092261C]
    c.eax = R32(c.esp + 0x138u);  // 004E5F6D mov eax, [esp+0x138]
    c.ecx = R32(c.esp + 0x13Cu);  // 004E5F74 mov ecx, [esp+0x13C]
    c.edx = R32(c.esp + 0x140u);  // 004E5F7B mov edx, [esp+0x140]
    Push(c, c.ebp);  // 004E5F82 push ebp
    W32(c.esp + 0x2A4u, c.eax);  // 004E5F83 mov [esp+0x2A4], eax
    c.eax = c.esp + 0x28Cu;  // 004E5F8A lea eax, [esp+0x28C]
    Push(c, c.eax);  // 004E5F91 push eax
    W32(c.esp + 0x2ACu, c.ecx);  // 004E5F92 mov [esp+0x2AC], ecx
    c.ecx = c.esp + 0x2A8u;  // 004E5F99 lea ecx, [esp+0x2A8]
    Push(c, c.ecx);  // 004E5FA0 push ecx
    Push(c, 0x54E3B2B6u);  // 004E5FA1 push 0x54E3B2B6
    Push(c, c.edi);  // 004E5FA6 push edi
    W32(c.esp + 0x2BCu, c.edx);  // 004E5FA7 mov [esp+0x2BC], edx
    CallAt(c, R32(0x9224C0u), 0x004E5FB4);  // 004E5FAE call [0x009224C0]
    c.ecx = c.esp + 0x164u;  // 004E5FB4 lea ecx, [esp+0x164]
    goto loc_004E5E14;  // 004E5FBB jmp 0x004E5E14
loc_004E5FC0:
    c.edx = c.esp + 0x12Cu;  // 004E5FC0 lea edx, [esp+0x12C]
    Push(c, c.edx);  // 004E5FC7 push edx
    c.ecx = c.esp + 0x324u;  // 004E5FC8 lea ecx, [esp+0x324]
    CallAt(c, 0x0011A170, 0x004E5FD4);  // 004E5FCF call 0x0011A170
    Push(c, c.eax);  // 004E5FD4 push eax
    c.eax = c.esp + 0x29Cu;  // 004E5FD5 lea eax, [esp+0x29C]
    Push(c, c.eax);  // 004E5FDC push eax
    W8(c.esp + 0x31Cu, uint8_t(0xAu));  // 004E5FDD mov byte ptr [esp+0x31C], 0x0A
    W32(c.esp + 0x18u, 0x345EAC56u);  // 004E5FE5 mov dword ptr [esp+0x18], 0x345EAC56
    CallAt(c, 0x0011D8B0, 0x004E5FF2);  // 004E5FED call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004E5FF2 mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004E5FF8 add esp, 0x08
    Push(c, c.eax);  // 004E5FFB push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E5FFC add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004E6007);  // 004E6002 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E6007 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E600B push ecx
    c.ebp = c.eax;  // 004E600C mov ebp, eax
    c.edx = c.esp + 0x34u;  // 004E600E lea edx, [esp+0x34]
    Push(c, c.edx);  // 004E6012 push edx
    c.ecx = c.ebp;  // 004E6013 mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004E601A);  // 004E6015 call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004E601A mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x30u);  // 004E601D mov eax, [esp+0x30]
    if (c.eax == c.ecx) {  // 004E6023 jnz 0x004E6054
        c.eax = c.esp + 0x154u;  // 004E6025 lea eax, [esp+0x154]
        Push(c, c.eax);  // 004E602C push eax
        c.ecx = c.esp + 0x2C8u;  // 004E602D lea ecx, [esp+0x2C8]
        Push(c, c.ecx);  // 004E6034 push ecx
        c.ecx = c.ebp;  // 004E6035 mov ecx, ebp
        W32(c.esp + 0x15Cu, 0x345EAC56u);  // 004E6037 mov dword ptr [esp+0x15C], 0x345EAC56
        W32(c.esp + 0x160u, c.ebx);  // 004E6042 mov [esp+0x160], ebx
        CallAt(c, 0x004608A0, 0x004E604E);  // 004E6049 call 0x004608A0
        c.eax = R32(c.eax);  // 004E604E mov eax, [eax]
        W32(c.esp + 0x30u, c.eax);  // 004E6050 mov [esp+0x30], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004E6054 mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E6057 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004E605F lea edx, [esp+0x324]
    Push(c, c.edx);  // 004E6066 push edx
    c.eax = c.esp + 0xD0u;  // 004E6067 lea eax, [esp+0xD0]
    Push(c, c.eax);  // 004E606E push eax
    Push(c, c.esi);  // 004E606F push esi
    W32(c.esp + 0xD8u, c.xmm[0].u[0]);  // 004E6070 movss [esp+0xD8], xmm0
    W32(c.esp + 0xDCu, c.xmm[0].u[0]);  // 004E6079 movss [esp+0xDC], xmm0
    W32(c.esp + 0xE0u, c.xmm[0].u[0]);  // 004E6082 movss [esp+0xE0], xmm0
    CallAt(c, R32(0x922620u), 0x004E6091);  // 004E608B call [0x00922620]
    c.ecx = R32(c.esp + 0xD8u);  // 004E6091 mov ecx, [esp+0xD8]
    c.edx = R32(c.esp + 0xDCu);  // 004E6098 mov edx, [esp+0xDC]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E609F movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0xE0u);  // 004E60A7 mov eax, [esp+0xE0]
    W32(c.esp + 0x1F8u, c.ecx);  // 004E60AE mov [esp+0x1F8], ecx
    c.ecx = c.esp + 0x330u;  // 004E60B5 lea ecx, [esp+0x330]
    W32(c.esp + 0x1FCu, c.edx);  // 004E60BC mov [esp+0x1FC], edx
    Push(c, c.ecx);  // 004E60C3 push ecx
    c.edx = c.esp + 0x64u;  // 004E60C4 lea edx, [esp+0x64]
    Push(c, c.edx);  // 004E60C8 push edx
    Push(c, c.esi);  // 004E60C9 push esi
    W32(c.esp + 0x20Cu, c.eax);  // 004E60CA mov [esp+0x20C], eax
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 004E60D1 movss [esp+0x6C], xmm0
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 004E60D7 movss [esp+0x70], xmm0
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 004E60DD movss [esp+0x74], xmm0
    CallAt(c, R32(0x92261Cu), 0x004E60E9);  // 004E60E3 call [0x0092261C]
    c.eax = R32(c.esp + 0x6Cu);  // 004E60E9 mov eax, [esp+0x6C]
    c.ecx = R32(c.esp + 0x70u);  // 004E60ED mov ecx, [esp+0x70]
    c.edx = R32(c.esp + 0x74u);  // 004E60F1 mov edx, [esp+0x74]
    Push(c, c.ebp);  // 004E60F5 push ebp
    W32(c.esp + 0x1D8u, c.eax);  // 004E60F6 mov [esp+0x1D8], eax
    c.eax = c.esp + 0x208u;  // 004E60FD lea eax, [esp+0x208]
    Push(c, c.eax);  // 004E6104 push eax
    W32(c.esp + 0x1E0u, c.ecx);  // 004E6105 mov [esp+0x1E0], ecx
    c.ecx = c.esp + 0x1DCu;  // 004E610C lea ecx, [esp+0x1DC]
    Push(c, c.ecx);  // 004E6113 push ecx
    Push(c, 0x54E3B2B6u);  // 004E6114 push 0x54E3B2B6
    Push(c, c.edi);  // 004E6119 push edi
    W32(c.esp + 0x1F0u, c.edx);  // 004E611A mov [esp+0x1F0], edx
    CallAt(c, R32(0x9224C0u), 0x004E6127);  // 004E6121 call [0x009224C0]
    c.ecx = c.esp + 0x158u;  // 004E6127 lea ecx, [esp+0x158]
loc_004E612E:
    c.esp = c.esp + 0x2Cu;  // 004E612E add esp, 0x2C
    W8(c.esp + 0x314u, uint8_t((c.ebx & 0xFF)));  // 004E6131 mov byte ptr [esp+0x314], bl
    CallAt(c, 0x0011D640, 0x004E613D);  // 004E6138 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 004E613D mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 004E6142 push eax
    Push(c, c.ecx);  // 004E6143 push ecx
    c.eax = c.esp;  // 004E6144 mov eax, esp
    W32(c.eax, c.edi);  // 004E6146 mov [eax], edi
    W32(c.esp + 0x18u, c.esp);  // 004E6148 mov [esp+0x18], esp
    CallAt(c, 0x0011E570, 0x004E6151);  // 004E614C call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004E6151 add esp, 0x08
loc_004E6154:
    Push(c, 0x3D4CCCCDu);  // 004E6154 push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x004E615E);  // 004E6159 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004E615E add esp, 0x04
    goto loc_004E5010;  // 004E6161 jmp 0x004E5010
}

// BroLvl_tunisia_WaitTillLoop_4E5006 (004E5006): a piece of FUN_004decb0 (+0xB6); the texts tag_driver; calls ScriptString_Equals, ScrHandle_GetString2C40, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, ScriptString_Release, Scr_WaitTill, ScrField_Default_59CB9DD1, Scr_Wait; the script interface's 0x922B38, 0x922620, 0x92261C, 0x9224C0; a loop; no return of its own (runs on or jumps on) (the same code as BroLvl_tunisia_WaitTillLoop_4DED66, 0x004DED66, of TUNISIA)
void BroLvl_tunisia_WaitTillLoop_4E5006(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    c.esp = c.esp;  // 004E5006 lea esp, [esp]
    c.ecx = c.ecx;  // 004E500D lea ecx, [ecx]
loc_004E5010:
    c.ecx = c.esp + 0x324u;  // 004E5010 lea ecx, [esp+0x324]
    Push(c, 0x7F5C28u);  // 004E5017 push 0x7F5C28
    Push(c, c.ecx);  // 004E501C push ecx
    CallAt(c, 0x0011D7C0, 0x004E5022);  // 004E501D call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004E5022 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_004E6154;  // 004E5027 jz 0x004E6154
    Push(c, c.esi);  // 004E502D push esi
    CallAt(c, R32(0x922B38u), 0x004E5034);  // 004E502E call [0x00922B38]
    x87_push(c, double(F(0x83EB94u)));  // 004E5034 fld [0x0083EB94]
    c.esp = c.esp + 0x4u;  // 004E503A add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 004E503D fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 004E503F fstp st0
    if (da > db) {  // 004E5041 jbe 0x004E504A
        c.eax = 0x1u;  // 004E5043 mov eax, 0x01
        goto loc_004E504C;  // 004E5048 jmp 0x004E504C
    }
    c.eax = 0u;  // 004E504A xor eax, eax
loc_004E504C:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004E504C cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 004E5057 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004E53B0;  // 004E505B jnp 0x004E53B0
loc_004E5061:
    Push(c, c.esi);  // 004E5061 push esi
    CallAt(c, R32(0x922B38u), 0x004E5068);  // 004E5062 call [0x00922B38]
    x87_push(c, double(F(0x83EB94u)));  // 004E5068 fld [0x0083EB94]
    c.esp = c.esp + 0x4u;  // 004E506E add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 004E5071 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 004E5073 fstp st0
    if (da > db) {  // 004E5075 jbe 0x004E507E
        c.eax = 0x1u;  // 004E5077 mov eax, 0x01
        goto loc_004E5080;  // 004E507C jmp 0x004E5080
    }
    c.eax = 0u;  // 004E507E xor eax, eax
loc_004E5080:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004E5080 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 004E508B lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.ecx = c.esp + 0x320u;  // 004E508F lea ecx, [esp+0x320]
    if (EvenParity(ua & ub)) {  // 004E5096 jnp 0x004E5240
        c.edx = c.esp + 0x140u;  // 004E509C lea edx, [esp+0x140]
        Push(c, c.edx);  // 004E50A3 push edx
        CallAt(c, 0x0011A170, 0x004E50A9);  // 004E50A4 call 0x0011A170
        Push(c, c.eax);  // 004E50A9 push eax
        c.eax = c.esp + 0x298u;  // 004E50AA lea eax, [esp+0x298]
        Push(c, c.eax);  // 004E50B1 push eax
        W8(c.esp + 0x31Cu, uint8_t(0x1u));  // 004E50B2 mov byte ptr [esp+0x31C], 0x01
        W32(c.esp + 0x18u, 0x3453EC23u);  // 004E50BA mov dword ptr [esp+0x18], 0x3453EC23
        CallAt(c, 0x0011D8B0, 0x004E50C7);  // 004E50C2 call 0x0011D8B0
        c.ecx = R32(0x921D6Cu);  // 004E50C7 mov ecx, [0x00921D6C]
        c.esp = c.esp + 0x8u;  // 004E50CD add esp, 0x08
        Push(c, c.eax);  // 004E50D0 push eax
        c.ecx = c.ecx + 0x19Cu;  // 004E50D1 add ecx, 0x19C
        CallAt(c, 0x004641E0, 0x004E50DC);  // 004E50D7 call 0x004641E0
        c.ecx = c.esp + 0x10u;  // 004E50DC lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 004E50E0 push ecx
        c.ebp = c.eax;  // 004E50E1 mov ebp, eax
        c.edx = c.esp + 0x38u;  // 004E50E3 lea edx, [esp+0x38]
        Push(c, c.edx);  // 004E50E7 push edx
        c.ecx = c.ebp;  // 004E50E8 mov ecx, ebp
        CallAt(c, 0x0045E6D0, 0x004E50EF);  // 004E50EA call 0x0045E6D0
        c.ecx = R32(c.ebp + 0x8u);  // 004E50EF mov ecx, [ebp+0x08]
        c.eax = R32(c.esp + 0x34u);  // 004E50F2 mov eax, [esp+0x34]
        if (c.eax == c.ecx) {  // 004E50F8 jnz 0x004E5129
            c.eax = c.esp + 0x184u;  // 004E50FA lea eax, [esp+0x184]
            Push(c, c.eax);  // 004E5101 push eax
            c.ecx = c.esp + 0x308u;  // 004E5102 lea ecx, [esp+0x308]
            Push(c, c.ecx);  // 004E5109 push ecx
            c.ecx = c.ebp;  // 004E510A mov ecx, ebp
            W32(c.esp + 0x18Cu, 0x3453EC23u);  // 004E510C mov dword ptr [esp+0x18C], 0x3453EC23
            W32(c.esp + 0x190u, c.ebx);  // 004E5117 mov [esp+0x190], ebx
            CallAt(c, 0x004608A0, 0x004E5123);  // 004E511E call 0x004608A0
            c.eax = R32(c.eax);  // 004E5123 mov eax, [eax]
            W32(c.esp + 0x34u, c.eax);  // 004E5125 mov [esp+0x34], eax
        }
        c.ebp = R32(c.eax + 0xCu);  // 004E5129 mov ebp, [eax+0x0C]
        LoadSS(c, 0, R32(0x922EB8u));  // 004E512C movss xmm0, dword ptr [0x00922EB8]
        c.edx = c.esp + 0x324u;  // 004E5134 lea edx, [esp+0x324]
        Push(c, c.edx);  // 004E513B push edx
        c.eax = c.esp + 0x118u;  // 004E513C lea eax, [esp+0x118]
        Push(c, c.eax);  // 004E5143 push eax
        Push(c, c.esi);  // 004E5144 push esi
        W32(c.esp + 0x120u, c.xmm[0].u[0]);  // 004E5145 movss [esp+0x120], xmm0
        W32(c.esp + 0x124u, c.xmm[0].u[0]);  // 004E514E movss [esp+0x124], xmm0
        W32(c.esp + 0x128u, c.xmm[0].u[0]);  // 004E5157 movss [esp+0x128], xmm0
        CallAt(c, R32(0x922620u), 0x004E5166);  // 004E5160 call [0x00922620]
        c.ecx = R32(c.esp + 0x120u);  // 004E5166 mov ecx, [esp+0x120]
        c.edx = R32(c.esp + 0x124u);  // 004E516D mov edx, [esp+0x124]
        LoadSS(c, 0, R32(0x922EB8u));  // 004E5174 movss xmm0, dword ptr [0x00922EB8]
        c.eax = R32(c.esp + 0x128u);  // 004E517C mov eax, [esp+0x128]
        W32(c.esp + 0x288u, c.ecx);  // 004E5183 mov [esp+0x288], ecx
        c.ecx = c.esp + 0x330u;  // 004E518A lea ecx, [esp+0x330]
        W32(c.esp + 0x28Cu, c.edx);  // 004E5191 mov [esp+0x28C], edx
        Push(c, c.ecx);  // 004E5198 push ecx
        c.edx = c.esp + 0x7Cu;  // 004E5199 lea edx, [esp+0x7C]
        Push(c, c.edx);  // 004E519D push edx
        Push(c, c.esi);  // 004E519E push esi
        W32(c.esp + 0x29Cu, c.eax);  // 004E519F mov [esp+0x29C], eax
        W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 004E51A6 movss [esp+0x84], xmm0
        W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 004E51AF movss [esp+0x88], xmm0
        W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 004E51B8 movss [esp+0x8C], xmm0
        CallAt(c, R32(0x92261Cu), 0x004E51C7);  // 004E51C1 call [0x0092261C]
        c.eax = R32(c.esp + 0x84u);  // 004E51C7 mov eax, [esp+0x84]
        c.ecx = R32(c.esp + 0x88u);  // 004E51CE mov ecx, [esp+0x88]
        c.edx = R32(c.esp + 0x8Cu);  // 004E51D5 mov edx, [esp+0x8C]
        Push(c, c.ebp);  // 004E51DC push ebp
        W32(c.esp + 0x1F0u, c.eax);  // 004E51DD mov [esp+0x1F0], eax
        c.eax = c.esp + 0x298u;  // 004E51E4 lea eax, [esp+0x298]
        Push(c, c.eax);  // 004E51EB push eax
        W32(c.esp + 0x1F8u, c.ecx);  // 004E51EC mov [esp+0x1F8], ecx
        c.ecx = c.esp + 0x1F4u;  // 004E51F3 lea ecx, [esp+0x1F4]
        Push(c, c.ecx);  // 004E51FA push ecx
        Push(c, 0x54E3B2B6u);  // 004E51FB push 0x54E3B2B6
        Push(c, c.edi);  // 004E5200 push edi
        W32(c.esp + 0x208u, c.edx);  // 004E5201 mov [esp+0x208], edx
        CallAt(c, R32(0x9224C0u), 0x004E520E);  // 004E5208 call [0x009224C0]
        c.esp = c.esp + 0x2Cu;  // 004E520E add esp, 0x2C
        c.ecx = c.esp + 0x140u;  // 004E5211 lea ecx, [esp+0x140]
        W8(c.esp + 0x314u, uint8_t((c.ebx & 0xFF)));  // 004E5218 mov byte ptr [esp+0x314], bl
        CallAt(c, 0x0011D640, 0x004E5224);  // 004E521F call 0x0011D640
        c.eax = 0x54E3B2B6u;  // 004E5224 mov eax, 0x54E3B2B6
        Push(c, c.eax);  // 004E5229 push eax
        Push(c, c.ecx);  // 004E522A push ecx
        c.eax = c.esp;  // 004E522B mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 004E522D mov [esp+0x18], esp
        W32(c.eax, c.edi);  // 004E5231 mov [eax], edi
        CallAt(c, 0x0011E570, 0x004E5238);  // 004E5233 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 004E5238 add esp, 0x08
        goto loc_004E5061;  // 004E523B jmp 0x004E5061
    }
    c.edx = c.esp + 0x148u;  // 004E5240 lea edx, [esp+0x148]
    Push(c, c.edx);  // 004E5247 push edx
    CallAt(c, 0x0011A170, 0x004E524D);  // 004E5248 call 0x0011A170
    Push(c, c.eax);  // 004E524D push eax
    c.eax = c.esp + 0x2B4u;  // 004E524E lea eax, [esp+0x2B4]
    Push(c, c.eax);  // 004E5255 push eax
    W8(c.esp + 0x31Cu, uint8_t(0x2u));  // 004E5256 mov byte ptr [esp+0x31C], 0x02
    W32(c.esp + 0x18u, 0x8BD5B2F2u);  // 004E525E mov dword ptr [esp+0x18], 0x8BD5B2F2
    CallAt(c, 0x0011D8B0, 0x004E526B);  // 004E5266 call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004E526B mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004E5271 add esp, 0x08
    Push(c, c.eax);  // 004E5274 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E5275 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004E5280);  // 004E527B call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E5280 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E5284 push ecx
    c.ebp = c.eax;  // 004E5285 mov ebp, eax
    c.edx = c.esp + 0x3Cu;  // 004E5287 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 004E528B push edx
    c.ecx = c.ebp;  // 004E528C mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004E5293);  // 004E528E call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004E5293 mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x38u);  // 004E5296 mov eax, [esp+0x38]
    if (c.eax == c.ecx) {  // 004E529C jnz 0x004E52CD
        c.eax = c.esp + 0x174u;  // 004E529E lea eax, [esp+0x174]
        Push(c, c.eax);  // 004E52A5 push eax
        c.ecx = c.esp + 0x2D8u;  // 004E52A6 lea ecx, [esp+0x2D8]
        Push(c, c.ecx);  // 004E52AD push ecx
        c.ecx = c.ebp;  // 004E52AE mov ecx, ebp
        W32(c.esp + 0x17Cu, 0x8BD5B2F2u);  // 004E52B0 mov dword ptr [esp+0x17C], 0x8BD5B2F2
        W32(c.esp + 0x180u, c.ebx);  // 004E52BB mov [esp+0x180], ebx
        CallAt(c, 0x004608A0, 0x004E52C7);  // 004E52C2 call 0x004608A0
        c.eax = R32(c.eax);  // 004E52C7 mov eax, [eax]
        W32(c.esp + 0x38u, c.eax);  // 004E52C9 mov [esp+0x38], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004E52CD mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E52D0 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004E52D8 lea edx, [esp+0x324]
    Push(c, c.edx);  // 004E52DF push edx
    c.eax = c.esp + 0x40u;  // 004E52E0 lea eax, [esp+0x40]
    Push(c, c.eax);  // 004E52E4 push eax
    Push(c, c.esi);  // 004E52E5 push esi
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 004E52E6 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 004E52EC movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 004E52F2 movss [esp+0x50], xmm0
    CallAt(c, R32(0x922620u), 0x004E52FE);  // 004E52F8 call [0x00922620]
    c.ecx = R32(c.esp + 0x48u);  // 004E52FE mov ecx, [esp+0x48]
    c.edx = R32(c.esp + 0x4Cu);  // 004E5302 mov edx, [esp+0x4C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E5306 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x50u);  // 004E530E mov eax, [esp+0x50]
    W32(c.esp + 0x240u, c.ecx);  // 004E5312 mov [esp+0x240], ecx
    c.ecx = c.esp + 0x330u;  // 004E5319 lea ecx, [esp+0x330]
    W32(c.esp + 0x244u, c.edx);  // 004E5320 mov [esp+0x244], edx
    Push(c, c.ecx);  // 004E5327 push ecx
    c.edx = c.esp + 0x94u;  // 004E5328 lea edx, [esp+0x94]
    Push(c, c.edx);  // 004E532F push edx
    Push(c, c.esi);  // 004E5330 push esi
    W32(c.esp + 0x254u, c.eax);  // 004E5331 mov [esp+0x254], eax
    W32(c.esp + 0x9Cu, c.xmm[0].u[0]);  // 004E5338 movss [esp+0x9C], xmm0
    W32(c.esp + 0xA0u, c.xmm[0].u[0]);  // 004E5341 movss [esp+0xA0], xmm0
    W32(c.esp + 0xA4u, c.xmm[0].u[0]);  // 004E534A movss [esp+0xA4], xmm0
    CallAt(c, R32(0x92261Cu), 0x004E5359);  // 004E5353 call [0x0092261C]
    c.eax = R32(c.esp + 0x9Cu);  // 004E5359 mov eax, [esp+0x9C]
    c.ecx = R32(c.esp + 0xA0u);  // 004E5360 mov ecx, [esp+0xA0]
    c.edx = R32(c.esp + 0xA4u);  // 004E5367 mov edx, [esp+0xA4]
    Push(c, c.ebp);  // 004E536E push ebp
    W32(c.esp + 0x1C0u, c.eax);  // 004E536F mov [esp+0x1C0], eax
    c.eax = c.esp + 0x250u;  // 004E5376 lea eax, [esp+0x250]
    Push(c, c.eax);  // 004E537D push eax
    W32(c.esp + 0x1C8u, c.ecx);  // 004E537E mov [esp+0x1C8], ecx
    c.ecx = c.esp + 0x1C4u;  // 004E5385 lea ecx, [esp+0x1C4]
    Push(c, c.ecx);  // 004E538C push ecx
    Push(c, 0x54E3B2B6u);  // 004E538D push 0x54E3B2B6
    Push(c, c.edi);  // 004E5392 push edi
    W32(c.esp + 0x1D8u, c.edx);  // 004E5393 mov [esp+0x1D8], edx
    CallAt(c, R32(0x9224C0u), 0x004E53A0);  // 004E539A call [0x009224C0]
    c.ecx = c.esp + 0x174u;  // 004E53A0 lea ecx, [esp+0x174]
    goto loc_004E612E;  // 004E53A7 jmp 0x004E612E
loc_004E53B0:
    Push(c, c.esi);  // 004E53B0 push esi
    CallAt(c, R32(0x922B38u), 0x004E53B7);  // 004E53B1 call [0x00922B38]
    x87_push(c, double(F(0x83EB94u)));  // 004E53B7 fld [0x0083EB94]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 004E53BD fxch st1
    c.esp = c.esp + 0x4u;  // 004E53BF add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 004E53C2 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 004E53C4 fstp st0
    if (da > db) {  // 004E53C6 jbe 0x004E53CF
        c.eax = 0x1u;  // 004E53C8 mov eax, 0x01
        goto loc_004E53D1;  // 004E53CD jmp 0x004E53D1
    }
    c.eax = 0u;  // 004E53CF xor eax, eax
loc_004E53D1:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004E53D1 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 004E53DC lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004E5FC0;  // 004E53E0 jnp 0x004E5FC0
    Push(c, c.ecx);  // 004E53E6 push ecx
    c.eax = c.esp;  // 004E53E7 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004E53E9 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 004E53ED mov [eax], esi
    CallAt(c, 0x00129400, 0x004E53F4);  // 004E53EF call 0x00129400
    c.ecx = R32(c.eax);  // 004E53F4 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 004E53F6 add esp, 0x04
    if (c.ecx != 0x7151174u) goto loc_004E58EF;  // 004E53FF jnz 0x004E58EF
    c.edx = c.esp + 0x150u;  // 004E5405 lea edx, [esp+0x150]
    Push(c, c.edx);  // 004E540C push edx
    c.ecx = c.esp + 0x324u;  // 004E540D lea ecx, [esp+0x324]
    CallAt(c, 0x0011A170, 0x004E5419);  // 004E5414 call 0x0011A170
    Push(c, c.eax);  // 004E5419 push eax
    c.eax = c.esp + 0x2A4u;  // 004E541A lea eax, [esp+0x2A4]
    Push(c, c.eax);  // 004E5421 push eax
    W8(c.esp + 0x31Cu, uint8_t(0x3u));  // 004E5422 mov byte ptr [esp+0x31C], 0x03
    W32(c.esp + 0x18u, 0x95F5DF60u);  // 004E542A mov dword ptr [esp+0x18], 0x95F5DF60
    CallAt(c, 0x0011D8B0, 0x004E5437);  // 004E5432 call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004E5437 mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004E543D add esp, 0x08
    Push(c, c.eax);  // 004E5440 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E5441 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004E544C);  // 004E5447 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E544C lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E5450 push ecx
    c.ebp = c.eax;  // 004E5451 mov ebp, eax
    c.edx = c.esp + 0x20u;  // 004E5453 lea edx, [esp+0x20]
    Push(c, c.edx);  // 004E5457 push edx
    c.ecx = c.ebp;  // 004E5458 mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004E545F);  // 004E545A call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004E545F mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x1Cu);  // 004E5462 mov eax, [esp+0x1C]
    if (c.eax == c.ecx) {  // 004E5468 jnz 0x004E5499
        c.eax = c.esp + 0x194u;  // 004E546A lea eax, [esp+0x194]
        Push(c, c.eax);  // 004E5471 push eax
        c.ecx = c.esp + 0x2E8u;  // 004E5472 lea ecx, [esp+0x2E8]
        Push(c, c.ecx);  // 004E5479 push ecx
        c.ecx = c.ebp;  // 004E547A mov ecx, ebp
        W32(c.esp + 0x19Cu, 0x95F5DF60u);  // 004E547C mov dword ptr [esp+0x19C], 0x95F5DF60
        W32(c.esp + 0x1A0u, c.ebx);  // 004E5487 mov [esp+0x1A0], ebx
        CallAt(c, 0x004608A0, 0x004E5493);  // 004E548E call 0x004608A0
        c.eax = R32(c.eax);  // 004E5493 mov eax, [eax]
        W32(c.esp + 0x1Cu, c.eax);  // 004E5495 mov [esp+0x1C], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004E5499 mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E549C movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004E54A4 lea edx, [esp+0x324]
    Push(c, c.edx);  // 004E54AB push edx
    c.eax = c.esp + 0x100u;  // 004E54AC lea eax, [esp+0x100]
    Push(c, c.eax);  // 004E54B3 push eax
    Push(c, c.esi);  // 004E54B4 push esi
    W32(c.esp + 0x108u, c.xmm[0].u[0]);  // 004E54B5 movss [esp+0x108], xmm0
    W32(c.esp + 0x10Cu, c.xmm[0].u[0]);  // 004E54BE movss [esp+0x10C], xmm0
    W32(c.esp + 0x110u, c.xmm[0].u[0]);  // 004E54C7 movss [esp+0x110], xmm0
    CallAt(c, R32(0x922620u), 0x004E54D6);  // 004E54D0 call [0x00922620]
    c.ecx = R32(c.esp + 0x108u);  // 004E54D6 mov ecx, [esp+0x108]
    c.edx = R32(c.esp + 0x10Cu);  // 004E54DD mov edx, [esp+0x10C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E54E4 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x110u);  // 004E54EC mov eax, [esp+0x110]
    W32(c.esp + 0x270u, c.ecx);  // 004E54F3 mov [esp+0x270], ecx
    c.ecx = c.esp + 0x330u;  // 004E54FA lea ecx, [esp+0x330]
    W32(c.esp + 0x274u, c.edx);  // 004E5501 mov [esp+0x274], edx
    Push(c, c.ecx);  // 004E5508 push ecx
    c.edx = c.esp + 0xACu;  // 004E5509 lea edx, [esp+0xAC]
    Push(c, c.edx);  // 004E5510 push edx
    Push(c, c.esi);  // 004E5511 push esi
    W32(c.esp + 0x284u, c.eax);  // 004E5512 mov [esp+0x284], eax
    W32(c.esp + 0xB4u, c.xmm[0].u[0]);  // 004E5519 movss [esp+0xB4], xmm0
    W32(c.esp + 0xB8u, c.xmm[0].u[0]);  // 004E5522 movss [esp+0xB8], xmm0
    W32(c.esp + 0xBCu, c.xmm[0].u[0]);  // 004E552B movss [esp+0xBC], xmm0
    CallAt(c, R32(0x92261Cu), 0x004E553A);  // 004E5534 call [0x0092261C]
    c.eax = R32(c.esp + 0xB4u);  // 004E553A mov eax, [esp+0xB4]
    c.ecx = R32(c.esp + 0xB8u);  // 004E5541 mov ecx, [esp+0xB8]
    c.edx = R32(c.esp + 0xBCu);  // 004E5548 mov edx, [esp+0xBC]
    Push(c, c.ebp);  // 004E554F push ebp
    W32(c.esp + 0x220u, c.eax);  // 004E5550 mov [esp+0x220], eax
    c.eax = c.esp + 0x280u;  // 004E5557 lea eax, [esp+0x280]
    Push(c, c.eax);  // 004E555E push eax
    W32(c.esp + 0x228u, c.ecx);  // 004E555F mov [esp+0x228], ecx
    c.ecx = c.esp + 0x224u;  // 004E5566 lea ecx, [esp+0x224]
    Push(c, c.ecx);  // 004E556D push ecx
    Push(c, 0x54E3B2B6u);  // 004E556E push 0x54E3B2B6
    Push(c, c.edi);  // 004E5573 push edi
    W32(c.esp + 0x238u, c.edx);  // 004E5574 mov [esp+0x238], edx
    CallAt(c, R32(0x9224C0u), 0x004E5581);  // 004E557B call [0x009224C0]
    c.ecx = c.esp + 0x17Cu;  // 004E5581 lea ecx, [esp+0x17C]
loc_004E5588:
    c.esp = c.esp + 0x2Cu;  // 004E5588 add esp, 0x2C
    W8(c.esp + 0x314u, uint8_t((c.ebx & 0xFF)));  // 004E558B mov byte ptr [esp+0x314], bl
    CallAt(c, 0x0011D640, 0x004E5597);  // 004E5592 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 004E5597 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 004E559C push eax
    Push(c, c.ecx);  // 004E559D push ecx
    c.eax = c.esp;  // 004E559E mov eax, esp
    W32(c.eax, c.edi);  // 004E55A0 mov [eax], edi
    W32(c.esp + 0x18u, c.esp);  // 004E55A2 mov [esp+0x18], esp
    CallAt(c, 0x0011E570, 0x004E55AB);  // 004E55A6 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004E55AB add esp, 0x08
    Push(c, c.ecx);  // 004E55AE push ecx
    c.eax = c.esp;  // 004E55AF mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004E55B1 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 004E55B5 mov [eax], esi
    CallAt(c, 0x00129400, 0x004E55BC);  // 004E55B7 call 0x00129400
    c.ecx = R32(c.eax);  // 004E55BC mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 004E55BE add esp, 0x04
    if (c.ecx != 0x7151174u) goto loc_004E578B;  // 004E55C7 jnz 0x004E578B
    Push(c, c.esi);  // 004E55CD push esi
    CallAt(c, R32(0x922B38u), 0x004E55D4);  // 004E55CE call [0x00922B38]
    x87_push(c, double(F(0x83EB94u)));  // 004E55D4 fld [0x0083EB94]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 004E55DA fxch st1
    c.esp = c.esp + 0x4u;  // 004E55DC add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 004E55DF fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 004E55E1 fstp st0
    if (da > db) {  // 004E55E3 jbe 0x004E55EC
        c.eax = 0x1u;  // 004E55E5 mov eax, 0x01
        goto loc_004E55EE;  // 004E55EA jmp 0x004E55EE
    }
    c.eax = 0u;  // 004E55EC xor eax, eax
loc_004E55EE:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004E55EE cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 004E55F9 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004E578B;  // 004E55FD jnp 0x004E578B
    c.edx = c.esp + 0x134u;  // 004E5603 lea edx, [esp+0x134]
    Push(c, c.edx);  // 004E560A push edx
    c.ecx = c.esp + 0x324u;  // 004E560B lea ecx, [esp+0x324]
    CallAt(c, 0x0011A170, 0x004E5617);  // 004E5612 call 0x0011A170
    Push(c, c.eax);  // 004E5617 push eax
    c.eax = c.esp + 0x2ACu;  // 004E5618 lea eax, [esp+0x2AC]
    Push(c, c.eax);  // 004E561F push eax
    W8(c.esp + 0x31Cu, uint8_t(0x4u));  // 004E5620 mov byte ptr [esp+0x31C], 0x04
    W32(c.esp + 0x18u, 0x8BA57D74u);  // 004E5628 mov dword ptr [esp+0x18], 0x8BA57D74
    CallAt(c, 0x0011D8B0, 0x004E5635);  // 004E5630 call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004E5635 mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004E563B add esp, 0x08
    Push(c, c.eax);  // 004E563E push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E563F add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004E564A);  // 004E5645 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E564A lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E564E push ecx
    c.ebp = c.eax;  // 004E564F mov ebp, eax
    c.edx = c.esp + 0x30u;  // 004E5651 lea edx, [esp+0x30]
    Push(c, c.edx);  // 004E5655 push edx
    c.ecx = c.ebp;  // 004E5656 mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004E565D);  // 004E5658 call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004E565D mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x2Cu);  // 004E5660 mov eax, [esp+0x2C]
    if (c.eax == c.ecx) {  // 004E5666 jnz 0x004E5697
        c.eax = c.esp + 0x15Cu;  // 004E5668 lea eax, [esp+0x15C]
        Push(c, c.eax);  // 004E566F push eax
        c.ecx = c.esp + 0x2F8u;  // 004E5670 lea ecx, [esp+0x2F8]
        Push(c, c.ecx);  // 004E5677 push ecx
        c.ecx = c.ebp;  // 004E5678 mov ecx, ebp
        W32(c.esp + 0x164u, 0x8BA57D74u);  // 004E567A mov dword ptr [esp+0x164], 0x8BA57D74
        W32(c.esp + 0x168u, c.ebx);  // 004E5685 mov [esp+0x168], ebx
        CallAt(c, 0x004608A0, 0x004E5691);  // 004E568C call 0x004608A0
        c.eax = R32(c.eax);  // 004E5691 mov eax, [eax]
        W32(c.esp + 0x2Cu, c.eax);  // 004E5693 mov [esp+0x2C], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004E5697 mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E569A movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004E56A2 lea edx, [esp+0x324]
    Push(c, c.edx);  // 004E56A9 push edx
    c.eax = c.esp + 0xE8u;  // 004E56AA lea eax, [esp+0xE8]
    Push(c, c.eax);  // 004E56B1 push eax
    Push(c, c.esi);  // 004E56B2 push esi
    W32(c.esp + 0xF0u, c.xmm[0].u[0]);  // 004E56B3 movss [esp+0xF0], xmm0
    W32(c.esp + 0xF4u, c.xmm[0].u[0]);  // 004E56BC movss [esp+0xF4], xmm0
    W32(c.esp + 0xF8u, c.xmm[0].u[0]);  // 004E56C5 movss [esp+0xF8], xmm0
    CallAt(c, R32(0x922620u), 0x004E56D4);  // 004E56CE call [0x00922620]
    c.ecx = R32(c.esp + 0xF0u);  // 004E56D4 mov ecx, [esp+0xF0]
    c.edx = R32(c.esp + 0xF4u);  // 004E56DB mov edx, [esp+0xF4]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E56E2 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0xF8u);  // 004E56EA mov eax, [esp+0xF8]
    W32(c.esp + 0x258u, c.ecx);  // 004E56F1 mov [esp+0x258], ecx
    c.ecx = c.esp + 0x330u;  // 004E56F8 lea ecx, [esp+0x330]
    W32(c.esp + 0x25Cu, c.edx);  // 004E56FF mov [esp+0x25C], edx
    Push(c, c.ecx);  // 004E5706 push ecx
    c.edx = c.esp + 0xC4u;  // 004E5707 lea edx, [esp+0xC4]
    Push(c, c.edx);  // 004E570E push edx
    Push(c, c.esi);  // 004E570F push esi
    W32(c.esp + 0x26Cu, c.eax);  // 004E5710 mov [esp+0x26C], eax
    W32(c.esp + 0xCCu, c.xmm[0].u[0]);  // 004E5717 movss [esp+0xCC], xmm0
    W32(c.esp + 0xD0u, c.xmm[0].u[0]);  // 004E5720 movss [esp+0xD0], xmm0
    W32(c.esp + 0xD4u, c.xmm[0].u[0]);  // 004E5729 movss [esp+0xD4], xmm0
    CallAt(c, R32(0x92261Cu), 0x004E5738);  // 004E5732 call [0x0092261C]
    c.eax = R32(c.esp + 0xCCu);  // 004E5738 mov eax, [esp+0xCC]
    c.ecx = R32(c.esp + 0xD0u);  // 004E573F mov ecx, [esp+0xD0]
    c.edx = R32(c.esp + 0xD4u);  // 004E5746 mov edx, [esp+0xD4]
    Push(c, c.ebp);  // 004E574D push ebp
    W32(c.esp + 0x238u, c.eax);  // 004E574E mov [esp+0x238], eax
    c.eax = c.esp + 0x268u;  // 004E5755 lea eax, [esp+0x268]
    Push(c, c.eax);  // 004E575C push eax
    W32(c.esp + 0x240u, c.ecx);  // 004E575D mov [esp+0x240], ecx
    c.ecx = c.esp + 0x23Cu;  // 004E5764 lea ecx, [esp+0x23C]
    Push(c, c.ecx);  // 004E576B push ecx
    Push(c, 0x54E3B2B6u);  // 004E576C push 0x54E3B2B6
    Push(c, c.edi);  // 004E5771 push edi
    W32(c.esp + 0x250u, c.edx);  // 004E5772 mov [esp+0x250], edx
    CallAt(c, R32(0x9224C0u), 0x004E577F);  // 004E5779 call [0x009224C0]
    c.ecx = c.esp + 0x160u;  // 004E577F lea ecx, [esp+0x160]
    goto loc_004E5588;  // 004E5786 jmp 0x004E5588
loc_004E578B:
    c.edx = c.esp + 0x144u;  // 004E578B lea edx, [esp+0x144]
    Push(c, c.edx);  // 004E5792 push edx
    c.ecx = c.esp + 0x324u;  // 004E5793 lea ecx, [esp+0x324]
    CallAt(c, 0x0011A170, 0x004E579F);  // 004E579A call 0x0011A170
    Push(c, c.eax);  // 004E579F push eax
    c.eax = c.esp + 0x2BCu;  // 004E57A0 lea eax, [esp+0x2BC]
    Push(c, c.eax);  // 004E57A7 push eax
    W8(c.esp + 0x31Cu, uint8_t(0x5u));  // 004E57A8 mov byte ptr [esp+0x31C], 0x05
    W32(c.esp + 0x18u, 0xBEBBF706u);  // 004E57B0 mov dword ptr [esp+0x18], 0xBEBBF706
    CallAt(c, 0x0011D8B0, 0x004E57BD);  // 004E57B8 call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004E57BD mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004E57C3 add esp, 0x08
    Push(c, c.eax);  // 004E57C6 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E57C7 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004E57D2);  // 004E57CD call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E57D2 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E57D6 push ecx
    c.ebp = c.eax;  // 004E57D7 mov ebp, eax
    c.edx = c.esp + 0x28u;  // 004E57D9 lea edx, [esp+0x28]
    Push(c, c.edx);  // 004E57DD push edx
    c.ecx = c.ebp;  // 004E57DE mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004E57E5);  // 004E57E0 call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004E57E5 mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x24u);  // 004E57E8 mov eax, [esp+0x24]
    if (c.eax == c.ecx) {  // 004E57EE jnz 0x004E581F
        c.eax = c.esp + 0x16Cu;  // 004E57F0 lea eax, [esp+0x16C]
        Push(c, c.eax);  // 004E57F7 push eax
        c.ecx = c.esp + 0x2C0u;  // 004E57F8 lea ecx, [esp+0x2C0]
        Push(c, c.ecx);  // 004E57FF push ecx
        c.ecx = c.ebp;  // 004E5800 mov ecx, ebp
        W32(c.esp + 0x174u, 0xBEBBF706u);  // 004E5802 mov dword ptr [esp+0x174], 0xBEBBF706
        W32(c.esp + 0x178u, c.ebx);  // 004E580D mov [esp+0x178], ebx
        CallAt(c, 0x004608A0, 0x004E5819);  // 004E5814 call 0x004608A0
        c.eax = R32(c.eax);  // 004E5819 mov eax, [eax]
        W32(c.esp + 0x24u, c.eax);  // 004E581B mov [esp+0x24], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004E581F mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E5822 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004E582A lea edx, [esp+0x324]
    Push(c, c.edx);  // 004E5831 push edx
    c.eax = c.esp + 0x4Cu;  // 004E5832 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 004E5836 push eax
    Push(c, c.esi);  // 004E5837 push esi
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 004E5838 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 004E583E movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 004E5844 movss [esp+0x5C], xmm0
    CallAt(c, R32(0x922620u), 0x004E5850);  // 004E584A call [0x00922620]
    c.ecx = R32(c.esp + 0x54u);  // 004E5850 mov ecx, [esp+0x54]
    c.edx = R32(c.esp + 0x58u);  // 004E5854 mov edx, [esp+0x58]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E5858 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x5Cu);  // 004E5860 mov eax, [esp+0x5C]
    W32(c.esp + 0x1BCu, c.ecx);  // 004E5864 mov [esp+0x1BC], ecx
    c.ecx = c.esp + 0x330u;  // 004E586B lea ecx, [esp+0x330]
    W32(c.esp + 0x1C0u, c.edx);  // 004E5872 mov [esp+0x1C0], edx
    Push(c, c.ecx);  // 004E5879 push ecx
    c.edx = c.esp + 0x70u;  // 004E587A lea edx, [esp+0x70]
    Push(c, c.edx);  // 004E587E push edx
    Push(c, c.esi);  // 004E587F push esi
    W32(c.esp + 0x1D0u, c.eax);  // 004E5880 mov [esp+0x1D0], eax
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 004E5887 movss [esp+0x78], xmm0
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 004E588D movss [esp+0x7C], xmm0
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 004E5893 movss [esp+0x80], xmm0
    CallAt(c, R32(0x92261Cu), 0x004E58A2);  // 004E589C call [0x0092261C]
    c.eax = R32(c.esp + 0x78u);  // 004E58A2 mov eax, [esp+0x78]
    c.ecx = R32(c.esp + 0x7Cu);  // 004E58A6 mov ecx, [esp+0x7C]
    c.edx = R32(c.esp + 0x80u);  // 004E58AA mov edx, [esp+0x80]
    Push(c, c.ebp);  // 004E58B1 push ebp
    W32(c.esp + 0x1E4u, c.eax);  // 004E58B2 mov [esp+0x1E4], eax
    c.eax = c.esp + 0x1CCu;  // 004E58B9 lea eax, [esp+0x1CC]
    Push(c, c.eax);  // 004E58C0 push eax
    W32(c.esp + 0x1ECu, c.ecx);  // 004E58C1 mov [esp+0x1EC], ecx
    c.ecx = c.esp + 0x1E8u;  // 004E58C8 lea ecx, [esp+0x1E8]
    Push(c, c.ecx);  // 004E58CF push ecx
    Push(c, 0x54E3B2B6u);  // 004E58D0 push 0x54E3B2B6
    Push(c, c.edi);  // 004E58D5 push edi
    W32(c.esp + 0x1FCu, c.edx);  // 004E58D6 mov [esp+0x1FC], edx
    CallAt(c, R32(0x9224C0u), 0x004E58E3);  // 004E58DD call [0x009224C0]
    c.ecx = c.esp + 0x170u;  // 004E58E3 lea ecx, [esp+0x170]
    goto loc_004E5E14;  // 004E58EA jmp 0x004E5E14
loc_004E58EF:
    Push(c, c.ecx);  // 004E58EF push ecx
    c.eax = c.esp;  // 004E58F0 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004E58F2 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 004E58F6 mov [eax], esi
    CallAt(c, 0x00129400, 0x004E58FD);  // 004E58F8 call 0x00129400
    c.ecx = R32(c.eax);  // 004E58FD mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 004E58FF add esp, 0x04
    ua = c.ecx; ub = 0x3798B4u;
    c.ecx = c.esp + 0x320u;  // 004E5908 lea ecx, [esp+0x320]
    if (ua != ub) goto loc_004E5E3F;  // 004E590F jnz 0x004E5E3F
    c.edx = c.esp + 0x13Cu;  // 004E5915 lea edx, [esp+0x13C]
    Push(c, c.edx);  // 004E591C push edx
    CallAt(c, 0x0011A170, 0x004E5922);  // 004E591D call 0x0011A170
    Push(c, c.eax);  // 004E5922 push eax
    c.eax = c.esp + 0x2A0u;  // 004E5923 lea eax, [esp+0x2A0]
    Push(c, c.eax);  // 004E592A push eax
    W8(c.esp + 0x31Cu, uint8_t(0x6u));  // 004E592B mov byte ptr [esp+0x31C], 0x06
    W32(c.esp + 0x18u, 0x95F5A760u);  // 004E5933 mov dword ptr [esp+0x18], 0x95F5A760
    CallAt(c, 0x0011D8B0, 0x004E5940);  // 004E593B call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004E5940 mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004E5946 add esp, 0x08
    Push(c, c.eax);  // 004E5949 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E594A add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004E5955);  // 004E5950 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E5955 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E5959 push ecx
    c.ebp = c.eax;  // 004E595A mov ebp, eax
    c.edx = c.esp + 0x18u;  // 004E595C lea edx, [esp+0x18]
    Push(c, c.edx);  // 004E5960 push edx
    c.ecx = c.ebp;  // 004E5961 mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004E5968);  // 004E5963 call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004E5968 mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x14u);  // 004E596B mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 004E5971 jnz 0x004E59A2
        c.eax = c.esp + 0x17Cu;  // 004E5973 lea eax, [esp+0x17C]
        Push(c, c.eax);  // 004E597A push eax
        c.ecx = c.esp + 0x2D0u;  // 004E597B lea ecx, [esp+0x2D0]
        Push(c, c.ecx);  // 004E5982 push ecx
        c.ecx = c.ebp;  // 004E5983 mov ecx, ebp
        W32(c.esp + 0x184u, 0x95F5A760u);  // 004E5985 mov dword ptr [esp+0x184], 0x95F5A760
        W32(c.esp + 0x188u, c.ebx);  // 004E5990 mov [esp+0x188], ebx
        CallAt(c, 0x004608A0, 0x004E599C);  // 004E5997 call 0x004608A0
        c.eax = R32(c.eax);  // 004E599C mov eax, [eax]
        W32(c.esp + 0x14u, c.eax);  // 004E599E mov [esp+0x14], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004E59A2 mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E59A5 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004E59AD lea edx, [esp+0x324]
    Push(c, c.edx);  // 004E59B4 push edx
    c.eax = c.esp + 0x7Cu;  // 004E59B5 lea eax, [esp+0x7C]
    Push(c, c.eax);  // 004E59B9 push eax
    Push(c, c.esi);  // 004E59BA push esi
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 004E59BB movss [esp+0x84], xmm0
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 004E59C4 movss [esp+0x88], xmm0
    W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 004E59CD movss [esp+0x8C], xmm0
    CallAt(c, R32(0x922620u), 0x004E59DC);  // 004E59D6 call [0x00922620]
    c.ecx = R32(c.esp + 0x84u);  // 004E59DC mov ecx, [esp+0x84]
    c.edx = R32(c.esp + 0x88u);  // 004E59E3 mov edx, [esp+0x88]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E59EA movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x8Cu);  // 004E59F2 mov eax, [esp+0x8C]
    W32(c.esp + 0x1ECu, c.ecx);  // 004E59F9 mov [esp+0x1EC], ecx
    c.ecx = c.esp + 0x330u;  // 004E5A00 lea ecx, [esp+0x330]
    W32(c.esp + 0x1F0u, c.edx);  // 004E5A07 mov [esp+0x1F0], edx
    Push(c, c.ecx);  // 004E5A0E push ecx
    c.edx = c.esp + 0xA0u;  // 004E5A0F lea edx, [esp+0xA0]
    Push(c, c.edx);  // 004E5A16 push edx
    Push(c, c.esi);  // 004E5A17 push esi
    W32(c.esp + 0x200u, c.eax);  // 004E5A18 mov [esp+0x200], eax
    W32(c.esp + 0xA8u, c.xmm[0].u[0]);  // 004E5A1F movss [esp+0xA8], xmm0
    W32(c.esp + 0xACu, c.xmm[0].u[0]);  // 004E5A28 movss [esp+0xAC], xmm0
    W32(c.esp + 0xB0u, c.xmm[0].u[0]);  // 004E5A31 movss [esp+0xB0], xmm0
    CallAt(c, R32(0x92261Cu), 0x004E5A40);  // 004E5A3A call [0x0092261C]
    c.eax = R32(c.esp + 0xA8u);  // 004E5A40 mov eax, [esp+0xA8]
    c.ecx = R32(c.esp + 0xACu);  // 004E5A47 mov ecx, [esp+0xAC]
    c.edx = R32(c.esp + 0xB0u);  // 004E5A4E mov edx, [esp+0xB0]
    Push(c, c.ebp);  // 004E5A55 push ebp
    W32(c.esp + 0x214u, c.eax);  // 004E5A56 mov [esp+0x214], eax
    c.eax = c.esp + 0x1FCu;  // 004E5A5D lea eax, [esp+0x1FC]
    Push(c, c.eax);  // 004E5A64 push eax
    W32(c.esp + 0x21Cu, c.ecx);  // 004E5A65 mov [esp+0x21C], ecx
    c.ecx = c.esp + 0x218u;  // 004E5A6C lea ecx, [esp+0x218]
    Push(c, c.ecx);  // 004E5A73 push ecx
    Push(c, 0x54E3B2B6u);  // 004E5A74 push 0x54E3B2B6
    Push(c, c.edi);  // 004E5A79 push edi
    W32(c.esp + 0x22Cu, c.edx);  // 004E5A7A mov [esp+0x22C], edx
    CallAt(c, R32(0x9224C0u), 0x004E5A87);  // 004E5A81 call [0x009224C0]
    c.ecx = c.esp + 0x168u;  // 004E5A87 lea ecx, [esp+0x168]
loc_004E5A8E:
    c.esp = c.esp + 0x2Cu;  // 004E5A8E add esp, 0x2C
    W8(c.esp + 0x314u, uint8_t((c.ebx & 0xFF)));  // 004E5A91 mov byte ptr [esp+0x314], bl
    CallAt(c, 0x0011D640, 0x004E5A9D);  // 004E5A98 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 004E5A9D mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 004E5AA2 push eax
    Push(c, c.ecx);  // 004E5AA3 push ecx
    c.eax = c.esp;  // 004E5AA4 mov eax, esp
    W32(c.eax, c.edi);  // 004E5AA6 mov [eax], edi
    W32(c.esp + 0x18u, c.esp);  // 004E5AA8 mov [esp+0x18], esp
    CallAt(c, 0x0011E570, 0x004E5AB1);  // 004E5AAC call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004E5AB1 add esp, 0x08
    Push(c, c.ecx);  // 004E5AB4 push ecx
    c.eax = c.esp;  // 004E5AB5 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004E5AB7 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 004E5ABB mov [eax], esi
    CallAt(c, 0x00129400, 0x004E5AC2);  // 004E5ABD call 0x00129400
    c.ecx = R32(c.eax);  // 004E5AC2 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 004E5AC4 add esp, 0x04
    if (c.ecx != 0x3798B4u) goto loc_004E5C91;  // 004E5ACD jnz 0x004E5C91
    Push(c, c.esi);  // 004E5AD3 push esi
    CallAt(c, R32(0x922B38u), 0x004E5ADA);  // 004E5AD4 call [0x00922B38]
    x87_push(c, double(F(0x83EB94u)));  // 004E5ADA fld [0x0083EB94]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 004E5AE0 fxch st1
    c.esp = c.esp + 0x4u;  // 004E5AE2 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 004E5AE5 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 004E5AE7 fstp st0
    if (da > db) {  // 004E5AE9 jbe 0x004E5AF2
        c.eax = 0x1u;  // 004E5AEB mov eax, 0x01
        goto loc_004E5AF4;  // 004E5AF0 jmp 0x004E5AF4
    }
    c.eax = 0u;  // 004E5AF2 xor eax, eax
loc_004E5AF4:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004E5AF4 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 004E5AFF lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004E5C91;  // 004E5B03 jnp 0x004E5C91
    c.edx = c.esp + 0x14Cu;  // 004E5B09 lea edx, [esp+0x14C]
    Push(c, c.edx);  // 004E5B10 push edx
    c.ecx = c.esp + 0x324u;  // 004E5B11 lea ecx, [esp+0x324]
    CallAt(c, 0x0011A170, 0x004E5B1D);  // 004E5B18 call 0x0011A170
    Push(c, c.eax);  // 004E5B1D push eax
    c.eax = c.esp + 0x2B0u;  // 004E5B1E lea eax, [esp+0x2B0]
    Push(c, c.eax);  // 004E5B25 push eax
    W8(c.esp + 0x31Cu, uint8_t(0x7u));  // 004E5B26 mov byte ptr [esp+0x31C], 0x07
    W32(c.esp + 0x18u, 0x8BA57D6Au);  // 004E5B2E mov dword ptr [esp+0x18], 0x8BA57D6A
    CallAt(c, 0x0011D8B0, 0x004E5B3B);  // 004E5B36 call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004E5B3B mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004E5B41 add esp, 0x08
    Push(c, c.eax);  // 004E5B44 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E5B45 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004E5B50);  // 004E5B4B call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E5B50 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E5B54 push ecx
    c.ebp = c.eax;  // 004E5B55 mov ebp, eax
    c.edx = c.esp + 0x1Cu;  // 004E5B57 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E5B5B push edx
    c.ecx = c.ebp;  // 004E5B5C mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004E5B63);  // 004E5B5E call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004E5B63 mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x18u);  // 004E5B66 mov eax, [esp+0x18]
    if (c.eax == c.ecx) {  // 004E5B6C jnz 0x004E5B9D
        c.eax = c.esp + 0x18Cu;  // 004E5B6E lea eax, [esp+0x18C]
        Push(c, c.eax);  // 004E5B75 push eax
        c.ecx = c.esp + 0x2F0u;  // 004E5B76 lea ecx, [esp+0x2F0]
        Push(c, c.ecx);  // 004E5B7D push ecx
        c.ecx = c.ebp;  // 004E5B7E mov ecx, ebp
        W32(c.esp + 0x194u, 0x8BA57D6Au);  // 004E5B80 mov dword ptr [esp+0x194], 0x8BA57D6A
        W32(c.esp + 0x198u, c.ebx);  // 004E5B8B mov [esp+0x198], ebx
        CallAt(c, 0x004608A0, 0x004E5B97);  // 004E5B92 call 0x004608A0
        c.eax = R32(c.eax);  // 004E5B97 mov eax, [eax]
        W32(c.esp + 0x18u, c.eax);  // 004E5B99 mov [esp+0x18], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004E5B9D mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E5BA0 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004E5BA8 lea edx, [esp+0x324]
    Push(c, c.edx);  // 004E5BAF push edx
    c.eax = c.esp + 0xACu;  // 004E5BB0 lea eax, [esp+0xAC]
    Push(c, c.eax);  // 004E5BB7 push eax
    Push(c, c.esi);  // 004E5BB8 push esi
    W32(c.esp + 0xB4u, c.xmm[0].u[0]);  // 004E5BB9 movss [esp+0xB4], xmm0
    W32(c.esp + 0xB8u, c.xmm[0].u[0]);  // 004E5BC2 movss [esp+0xB8], xmm0
    W32(c.esp + 0xBCu, c.xmm[0].u[0]);  // 004E5BCB movss [esp+0xBC], xmm0
    CallAt(c, R32(0x922620u), 0x004E5BDA);  // 004E5BD4 call [0x00922620]
    c.ecx = R32(c.esp + 0xB4u);  // 004E5BDA mov ecx, [esp+0xB4]
    c.edx = R32(c.esp + 0xB8u);  // 004E5BE1 mov edx, [esp+0xB8]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E5BE8 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0xBCu);  // 004E5BF0 mov eax, [esp+0xBC]
    W32(c.esp + 0x21Cu, c.ecx);  // 004E5BF7 mov [esp+0x21C], ecx
    c.ecx = c.esp + 0x330u;  // 004E5BFE lea ecx, [esp+0x330]
    W32(c.esp + 0x220u, c.edx);  // 004E5C05 mov [esp+0x220], edx
    Push(c, c.ecx);  // 004E5C0C push ecx
    c.edx = c.esp + 0xD0u;  // 004E5C0D lea edx, [esp+0xD0]
    Push(c, c.edx);  // 004E5C14 push edx
    Push(c, c.esi);  // 004E5C15 push esi
    W32(c.esp + 0x230u, c.eax);  // 004E5C16 mov [esp+0x230], eax
    W32(c.esp + 0xD8u, c.xmm[0].u[0]);  // 004E5C1D movss [esp+0xD8], xmm0
    W32(c.esp + 0xDCu, c.xmm[0].u[0]);  // 004E5C26 movss [esp+0xDC], xmm0
    W32(c.esp + 0xE0u, c.xmm[0].u[0]);  // 004E5C2F movss [esp+0xE0], xmm0
    CallAt(c, R32(0x92261Cu), 0x004E5C3E);  // 004E5C38 call [0x0092261C]
    c.eax = R32(c.esp + 0xD8u);  // 004E5C3E mov eax, [esp+0xD8]
    c.ecx = R32(c.esp + 0xDCu);  // 004E5C45 mov ecx, [esp+0xDC]
    c.edx = R32(c.esp + 0xE0u);  // 004E5C4C mov edx, [esp+0xE0]
    Push(c, c.ebp);  // 004E5C53 push ebp
    W32(c.esp + 0x244u, c.eax);  // 004E5C54 mov [esp+0x244], eax
    c.eax = c.esp + 0x22Cu;  // 004E5C5B lea eax, [esp+0x22C]
    Push(c, c.eax);  // 004E5C62 push eax
    W32(c.esp + 0x24Cu, c.ecx);  // 004E5C63 mov [esp+0x24C], ecx
    c.ecx = c.esp + 0x248u;  // 004E5C6A lea ecx, [esp+0x248]
    Push(c, c.ecx);  // 004E5C71 push ecx
    Push(c, 0x54E3B2B6u);  // 004E5C72 push 0x54E3B2B6
    Push(c, c.edi);  // 004E5C77 push edi
    W32(c.esp + 0x25Cu, c.edx);  // 004E5C78 mov [esp+0x25C], edx
    CallAt(c, R32(0x9224C0u), 0x004E5C85);  // 004E5C7F call [0x009224C0]
    c.ecx = c.esp + 0x178u;  // 004E5C85 lea ecx, [esp+0x178]
    goto loc_004E5A8E;  // 004E5C8C jmp 0x004E5A8E
loc_004E5C91:
    c.edx = c.esp + 0x130u;  // 004E5C91 lea edx, [esp+0x130]
    Push(c, c.edx);  // 004E5C98 push edx
    c.ecx = c.esp + 0x324u;  // 004E5C99 lea ecx, [esp+0x324]
    CallAt(c, 0x0011A170, 0x004E5CA5);  // 004E5CA0 call 0x0011A170
    Push(c, c.eax);  // 004E5CA5 push eax
    c.eax = c.esp + 0x2A8u;  // 004E5CA6 lea eax, [esp+0x2A8]
    Push(c, c.eax);  // 004E5CAD push eax
    W8(c.esp + 0x31Cu, uint8_t(0x8u));  // 004E5CAE mov byte ptr [esp+0x31C], 0x08
    W32(c.esp + 0x18u, 0xBEB4F706u);  // 004E5CB6 mov dword ptr [esp+0x18], 0xBEB4F706
    CallAt(c, 0x0011D8B0, 0x004E5CC3);  // 004E5CBE call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004E5CC3 mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004E5CC9 add esp, 0x08
    Push(c, c.eax);  // 004E5CCC push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E5CCD add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004E5CD8);  // 004E5CD3 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E5CD8 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E5CDC push ecx
    c.ebp = c.eax;  // 004E5CDD mov ebp, eax
    c.edx = c.esp + 0x24u;  // 004E5CDF lea edx, [esp+0x24]
    Push(c, c.edx);  // 004E5CE3 push edx
    c.ecx = c.ebp;  // 004E5CE4 mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004E5CEB);  // 004E5CE6 call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004E5CEB mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x20u);  // 004E5CEE mov eax, [esp+0x20]
    if (c.eax == c.ecx) {  // 004E5CF4 jnz 0x004E5D25
        c.eax = c.esp + 0x19Cu;  // 004E5CF6 lea eax, [esp+0x19C]
        Push(c, c.eax);  // 004E5CFD push eax
        c.ecx = c.esp + 0x2E0u;  // 004E5CFE lea ecx, [esp+0x2E0]
        Push(c, c.ecx);  // 004E5D05 push ecx
        c.ecx = c.ebp;  // 004E5D06 mov ecx, ebp
        W32(c.esp + 0x1A4u, 0xBEB4F706u);  // 004E5D08 mov dword ptr [esp+0x1A4], 0xBEB4F706
        W32(c.esp + 0x1A8u, c.ebx);  // 004E5D13 mov [esp+0x1A8], ebx
        CallAt(c, 0x004608A0, 0x004E5D1F);  // 004E5D1A call 0x004608A0
        c.eax = R32(c.eax);  // 004E5D1F mov eax, [eax]
        W32(c.esp + 0x20u, c.eax);  // 004E5D21 mov [esp+0x20], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004E5D25 mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E5D28 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004E5D30 lea edx, [esp+0x324]
    Push(c, c.edx);  // 004E5D37 push edx
    c.eax = c.esp + 0xDCu;  // 004E5D38 lea eax, [esp+0xDC]
    Push(c, c.eax);  // 004E5D3F push eax
    Push(c, c.esi);  // 004E5D40 push esi
    W32(c.esp + 0xE4u, c.xmm[0].u[0]);  // 004E5D41 movss [esp+0xE4], xmm0
    W32(c.esp + 0xE8u, c.xmm[0].u[0]);  // 004E5D4A movss [esp+0xE8], xmm0
    W32(c.esp + 0xECu, c.xmm[0].u[0]);  // 004E5D53 movss [esp+0xEC], xmm0
    CallAt(c, R32(0x922620u), 0x004E5D62);  // 004E5D5C call [0x00922620]
    c.ecx = R32(c.esp + 0xE4u);  // 004E5D62 mov ecx, [esp+0xE4]
    c.edx = R32(c.esp + 0xE8u);  // 004E5D69 mov edx, [esp+0xE8]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E5D70 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0xECu);  // 004E5D78 mov eax, [esp+0xEC]
    W32(c.esp + 0x24Cu, c.ecx);  // 004E5D7F mov [esp+0x24C], ecx
    c.ecx = c.esp + 0x330u;  // 004E5D86 lea ecx, [esp+0x330]
    W32(c.esp + 0x250u, c.edx);  // 004E5D8D mov [esp+0x250], edx
    Push(c, c.ecx);  // 004E5D94 push ecx
    c.edx = c.esp + 0x100u;  // 004E5D95 lea edx, [esp+0x100]
    Push(c, c.edx);  // 004E5D9C push edx
    Push(c, c.esi);  // 004E5D9D push esi
    W32(c.esp + 0x260u, c.eax);  // 004E5D9E mov [esp+0x260], eax
    W32(c.esp + 0x108u, c.xmm[0].u[0]);  // 004E5DA5 movss [esp+0x108], xmm0
    W32(c.esp + 0x10Cu, c.xmm[0].u[0]);  // 004E5DAE movss [esp+0x10C], xmm0
    W32(c.esp + 0x110u, c.xmm[0].u[0]);  // 004E5DB7 movss [esp+0x110], xmm0
    CallAt(c, R32(0x92261Cu), 0x004E5DC6);  // 004E5DC0 call [0x0092261C]
    c.eax = R32(c.esp + 0x108u);  // 004E5DC6 mov eax, [esp+0x108]
    c.ecx = R32(c.esp + 0x10Cu);  // 004E5DCD mov ecx, [esp+0x10C]
    c.edx = R32(c.esp + 0x110u);  // 004E5DD4 mov edx, [esp+0x110]
    Push(c, c.ebp);  // 004E5DDB push ebp
    W32(c.esp + 0x274u, c.eax);  // 004E5DDC mov [esp+0x274], eax
    c.eax = c.esp + 0x25Cu;  // 004E5DE3 lea eax, [esp+0x25C]
    Push(c, c.eax);  // 004E5DEA push eax
    W32(c.esp + 0x27Cu, c.ecx);  // 004E5DEB mov [esp+0x27C], ecx
    c.ecx = c.esp + 0x278u;  // 004E5DF2 lea ecx, [esp+0x278]
    Push(c, c.ecx);  // 004E5DF9 push ecx
    Push(c, 0x54E3B2B6u);  // 004E5DFA push 0x54E3B2B6
    Push(c, c.edi);  // 004E5DFF push edi
    W32(c.esp + 0x28Cu, c.edx);  // 004E5E00 mov [esp+0x28C], edx
    CallAt(c, R32(0x9224C0u), 0x004E5E0D);  // 004E5E07 call [0x009224C0]
    c.ecx = c.esp + 0x15Cu;  // 004E5E0D lea ecx, [esp+0x15C]
loc_004E5E14:
    c.esp = c.esp + 0x2Cu;  // 004E5E14 add esp, 0x2C
    W8(c.esp + 0x314u, uint8_t((c.ebx & 0xFF)));  // 004E5E17 mov byte ptr [esp+0x314], bl
    CallAt(c, 0x0011D640, 0x004E5E23);  // 004E5E1E call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 004E5E23 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 004E5E28 push eax
    Push(c, c.ecx);  // 004E5E29 push ecx
    c.eax = c.esp;  // 004E5E2A mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004E5E2C mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 004E5E30 mov [eax], edi
    CallAt(c, 0x0011E570, 0x004E5E37);  // 004E5E32 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004E5E37 add esp, 0x08
    goto loc_004E53B0;  // 004E5E3A jmp 0x004E53B0
loc_004E5E3F:
    c.edx = c.esp + 0x138u;  // 004E5E3F lea edx, [esp+0x138]
    Push(c, c.edx);  // 004E5E46 push edx
    CallAt(c, 0x0011A170, 0x004E5E4C);  // 004E5E47 call 0x0011A170
    Push(c, c.eax);  // 004E5E4C push eax
    c.eax = c.esp + 0x2B8u;  // 004E5E4D lea eax, [esp+0x2B8]
    Push(c, c.eax);  // 004E5E54 push eax
    W8(c.esp + 0x31Cu, uint8_t(0x9u));  // 004E5E55 mov byte ptr [esp+0x31C], 0x09
    W32(c.esp + 0x18u, 0x8AA69263u);  // 004E5E5D mov dword ptr [esp+0x18], 0x8AA69263
    CallAt(c, 0x0011D8B0, 0x004E5E6A);  // 004E5E65 call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004E5E6A mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004E5E70 add esp, 0x08
    Push(c, c.eax);  // 004E5E73 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E5E74 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004E5E7F);  // 004E5E7A call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E5E7F lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E5E83 push ecx
    c.ebp = c.eax;  // 004E5E84 mov ebp, eax
    c.edx = c.esp + 0x2Cu;  // 004E5E86 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 004E5E8A push edx
    c.ecx = c.ebp;  // 004E5E8B mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004E5E92);  // 004E5E8D call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004E5E92 mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x28u);  // 004E5E95 mov eax, [esp+0x28]
    if (c.eax == c.ecx) {  // 004E5E9B jnz 0x004E5ECC
        c.eax = c.esp + 0x164u;  // 004E5E9D lea eax, [esp+0x164]
        Push(c, c.eax);  // 004E5EA4 push eax
        c.ecx = c.esp + 0x300u;  // 004E5EA5 lea ecx, [esp+0x300]
        Push(c, c.ecx);  // 004E5EAC push ecx
        c.ecx = c.ebp;  // 004E5EAD mov ecx, ebp
        W32(c.esp + 0x16Cu, 0x8AA69263u);  // 004E5EAF mov dword ptr [esp+0x16C], 0x8AA69263
        W32(c.esp + 0x170u, c.ebx);  // 004E5EBA mov [esp+0x170], ebx
        CallAt(c, 0x004608A0, 0x004E5EC6);  // 004E5EC1 call 0x004608A0
        c.eax = R32(c.eax);  // 004E5EC6 mov eax, [eax]
        W32(c.esp + 0x28u, c.eax);  // 004E5EC8 mov [esp+0x28], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004E5ECC mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E5ECF movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004E5ED7 lea edx, [esp+0x324]
    Push(c, c.edx);  // 004E5EDE push edx
    c.eax = c.esp + 0x10Cu;  // 004E5EDF lea eax, [esp+0x10C]
    Push(c, c.eax);  // 004E5EE6 push eax
    Push(c, c.esi);  // 004E5EE7 push esi
    W32(c.esp + 0x114u, c.xmm[0].u[0]);  // 004E5EE8 movss [esp+0x114], xmm0
    W32(c.esp + 0x118u, c.xmm[0].u[0]);  // 004E5EF1 movss [esp+0x118], xmm0
    W32(c.esp + 0x11Cu, c.xmm[0].u[0]);  // 004E5EFA movss [esp+0x11C], xmm0
    CallAt(c, R32(0x922620u), 0x004E5F09);  // 004E5F03 call [0x00922620]
    c.ecx = R32(c.esp + 0x114u);  // 004E5F09 mov ecx, [esp+0x114]
    c.edx = R32(c.esp + 0x118u);  // 004E5F10 mov edx, [esp+0x118]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E5F17 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x11Cu);  // 004E5F1F mov eax, [esp+0x11C]
    W32(c.esp + 0x27Cu, c.ecx);  // 004E5F26 mov [esp+0x27C], ecx
    c.ecx = c.esp + 0x330u;  // 004E5F2D lea ecx, [esp+0x330]
    W32(c.esp + 0x280u, c.edx);  // 004E5F34 mov [esp+0x280], edx
    Push(c, c.ecx);  // 004E5F3B push ecx
    c.edx = c.esp + 0x130u;  // 004E5F3C lea edx, [esp+0x130]
    Push(c, c.edx);  // 004E5F43 push edx
    Push(c, c.esi);  // 004E5F44 push esi
    W32(c.esp + 0x290u, c.eax);  // 004E5F45 mov [esp+0x290], eax
    W32(c.esp + 0x138u, c.xmm[0].u[0]);  // 004E5F4C movss [esp+0x138], xmm0
    W32(c.esp + 0x13Cu, c.xmm[0].u[0]);  // 004E5F55 movss [esp+0x13C], xmm0
    W32(c.esp + 0x140u, c.xmm[0].u[0]);  // 004E5F5E movss [esp+0x140], xmm0
    CallAt(c, R32(0x92261Cu), 0x004E5F6D);  // 004E5F67 call [0x0092261C]
    c.eax = R32(c.esp + 0x138u);  // 004E5F6D mov eax, [esp+0x138]
    c.ecx = R32(c.esp + 0x13Cu);  // 004E5F74 mov ecx, [esp+0x13C]
    c.edx = R32(c.esp + 0x140u);  // 004E5F7B mov edx, [esp+0x140]
    Push(c, c.ebp);  // 004E5F82 push ebp
    W32(c.esp + 0x2A4u, c.eax);  // 004E5F83 mov [esp+0x2A4], eax
    c.eax = c.esp + 0x28Cu;  // 004E5F8A lea eax, [esp+0x28C]
    Push(c, c.eax);  // 004E5F91 push eax
    W32(c.esp + 0x2ACu, c.ecx);  // 004E5F92 mov [esp+0x2AC], ecx
    c.ecx = c.esp + 0x2A8u;  // 004E5F99 lea ecx, [esp+0x2A8]
    Push(c, c.ecx);  // 004E5FA0 push ecx
    Push(c, 0x54E3B2B6u);  // 004E5FA1 push 0x54E3B2B6
    Push(c, c.edi);  // 004E5FA6 push edi
    W32(c.esp + 0x2BCu, c.edx);  // 004E5FA7 mov [esp+0x2BC], edx
    CallAt(c, R32(0x9224C0u), 0x004E5FB4);  // 004E5FAE call [0x009224C0]
    c.ecx = c.esp + 0x164u;  // 004E5FB4 lea ecx, [esp+0x164]
    goto loc_004E5E14;  // 004E5FBB jmp 0x004E5E14
loc_004E5FC0:
    c.edx = c.esp + 0x12Cu;  // 004E5FC0 lea edx, [esp+0x12C]
    Push(c, c.edx);  // 004E5FC7 push edx
    c.ecx = c.esp + 0x324u;  // 004E5FC8 lea ecx, [esp+0x324]
    CallAt(c, 0x0011A170, 0x004E5FD4);  // 004E5FCF call 0x0011A170
    Push(c, c.eax);  // 004E5FD4 push eax
    c.eax = c.esp + 0x29Cu;  // 004E5FD5 lea eax, [esp+0x29C]
    Push(c, c.eax);  // 004E5FDC push eax
    W8(c.esp + 0x31Cu, uint8_t(0xAu));  // 004E5FDD mov byte ptr [esp+0x31C], 0x0A
    W32(c.esp + 0x18u, 0x345EAC56u);  // 004E5FE5 mov dword ptr [esp+0x18], 0x345EAC56
    CallAt(c, 0x0011D8B0, 0x004E5FF2);  // 004E5FED call 0x0011D8B0
    c.ecx = R32(0x921D6Cu);  // 004E5FF2 mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004E5FF8 add esp, 0x08
    Push(c, c.eax);  // 004E5FFB push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E5FFC add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004E6007);  // 004E6002 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E6007 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E600B push ecx
    c.ebp = c.eax;  // 004E600C mov ebp, eax
    c.edx = c.esp + 0x34u;  // 004E600E lea edx, [esp+0x34]
    Push(c, c.edx);  // 004E6012 push edx
    c.ecx = c.ebp;  // 004E6013 mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x004E601A);  // 004E6015 call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 004E601A mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x30u);  // 004E601D mov eax, [esp+0x30]
    if (c.eax == c.ecx) {  // 004E6023 jnz 0x004E6054
        c.eax = c.esp + 0x154u;  // 004E6025 lea eax, [esp+0x154]
        Push(c, c.eax);  // 004E602C push eax
        c.ecx = c.esp + 0x2C8u;  // 004E602D lea ecx, [esp+0x2C8]
        Push(c, c.ecx);  // 004E6034 push ecx
        c.ecx = c.ebp;  // 004E6035 mov ecx, ebp
        W32(c.esp + 0x15Cu, 0x345EAC56u);  // 004E6037 mov dword ptr [esp+0x15C], 0x345EAC56
        W32(c.esp + 0x160u, c.ebx);  // 004E6042 mov [esp+0x160], ebx
        CallAt(c, 0x004608A0, 0x004E604E);  // 004E6049 call 0x004608A0
        c.eax = R32(c.eax);  // 004E604E mov eax, [eax]
        W32(c.esp + 0x30u, c.eax);  // 004E6050 mov [esp+0x30], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004E6054 mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E6057 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x324u;  // 004E605F lea edx, [esp+0x324]
    Push(c, c.edx);  // 004E6066 push edx
    c.eax = c.esp + 0xD0u;  // 004E6067 lea eax, [esp+0xD0]
    Push(c, c.eax);  // 004E606E push eax
    Push(c, c.esi);  // 004E606F push esi
    W32(c.esp + 0xD8u, c.xmm[0].u[0]);  // 004E6070 movss [esp+0xD8], xmm0
    W32(c.esp + 0xDCu, c.xmm[0].u[0]);  // 004E6079 movss [esp+0xDC], xmm0
    W32(c.esp + 0xE0u, c.xmm[0].u[0]);  // 004E6082 movss [esp+0xE0], xmm0
    CallAt(c, R32(0x922620u), 0x004E6091);  // 004E608B call [0x00922620]
    c.ecx = R32(c.esp + 0xD8u);  // 004E6091 mov ecx, [esp+0xD8]
    c.edx = R32(c.esp + 0xDCu);  // 004E6098 mov edx, [esp+0xDC]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E609F movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0xE0u);  // 004E60A7 mov eax, [esp+0xE0]
    W32(c.esp + 0x1F8u, c.ecx);  // 004E60AE mov [esp+0x1F8], ecx
    c.ecx = c.esp + 0x330u;  // 004E60B5 lea ecx, [esp+0x330]
    W32(c.esp + 0x1FCu, c.edx);  // 004E60BC mov [esp+0x1FC], edx
    Push(c, c.ecx);  // 004E60C3 push ecx
    c.edx = c.esp + 0x64u;  // 004E60C4 lea edx, [esp+0x64]
    Push(c, c.edx);  // 004E60C8 push edx
    Push(c, c.esi);  // 004E60C9 push esi
    W32(c.esp + 0x20Cu, c.eax);  // 004E60CA mov [esp+0x20C], eax
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 004E60D1 movss [esp+0x6C], xmm0
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 004E60D7 movss [esp+0x70], xmm0
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 004E60DD movss [esp+0x74], xmm0
    CallAt(c, R32(0x92261Cu), 0x004E60E9);  // 004E60E3 call [0x0092261C]
    c.eax = R32(c.esp + 0x6Cu);  // 004E60E9 mov eax, [esp+0x6C]
    c.ecx = R32(c.esp + 0x70u);  // 004E60ED mov ecx, [esp+0x70]
    c.edx = R32(c.esp + 0x74u);  // 004E60F1 mov edx, [esp+0x74]
    Push(c, c.ebp);  // 004E60F5 push ebp
    W32(c.esp + 0x1D8u, c.eax);  // 004E60F6 mov [esp+0x1D8], eax
    c.eax = c.esp + 0x208u;  // 004E60FD lea eax, [esp+0x208]
    Push(c, c.eax);  // 004E6104 push eax
    W32(c.esp + 0x1E0u, c.ecx);  // 004E6105 mov [esp+0x1E0], ecx
    c.ecx = c.esp + 0x1DCu;  // 004E610C lea ecx, [esp+0x1DC]
    Push(c, c.ecx);  // 004E6113 push ecx
    Push(c, 0x54E3B2B6u);  // 004E6114 push 0x54E3B2B6
    Push(c, c.edi);  // 004E6119 push edi
    W32(c.esp + 0x1F0u, c.edx);  // 004E611A mov [esp+0x1F0], edx
    CallAt(c, R32(0x9224C0u), 0x004E6127);  // 004E6121 call [0x009224C0]
    c.ecx = c.esp + 0x158u;  // 004E6127 lea ecx, [esp+0x158]
loc_004E612E:
    c.esp = c.esp + 0x2Cu;  // 004E612E add esp, 0x2C
    W8(c.esp + 0x314u, uint8_t((c.ebx & 0xFF)));  // 004E6131 mov byte ptr [esp+0x314], bl
    CallAt(c, 0x0011D640, 0x004E613D);  // 004E6138 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 004E613D mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 004E6142 push eax
    Push(c, c.ecx);  // 004E6143 push ecx
    c.eax = c.esp;  // 004E6144 mov eax, esp
    W32(c.eax, c.edi);  // 004E6146 mov [eax], edi
    W32(c.esp + 0x18u, c.esp);  // 004E6148 mov [esp+0x18], esp
    CallAt(c, 0x0011E570, 0x004E6151);  // 004E614C call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004E6151 add esp, 0x08
loc_004E6154:
    Push(c, 0x3D4CCCCDu);  // 004E6154 push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x004E615E);  // 004E6159 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004E615E add esp, 0x04
    goto loc_004E5010;  // 004E6161 jmp 0x004E5010
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004CC810) { decomp::BroLvl_tunisia_WaitTill_4CC810(ctx); }
DECOMP_FUNC(004D530D) { decomp::BroLvl_tunisia_TankPathSwitches_WaitTillLoop_4D530D(ctx); }
DECOMP_FUNC(004DED64) { decomp::BroLvl_tunisia_WaitTillLoop_4DED64(ctx); }
DECOMP_FUNC(004DED66) { decomp::BroLvl_tunisia_WaitTillLoop_4DED66(ctx); }
DECOMP_FUNC(004E5004) { decomp::BroLvl_tunisia_WaitTillLoop_4E5004(ctx); }
DECOMP_FUNC(004E5006) { decomp::BroLvl_tunisia_WaitTillLoop_4E5006(ctx); }
