// script / PROLOGUE mission section, agent 1 round 84: prologue level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_prologue_RunOn_439E70 (00439E70): calls ScriptString_Equals, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, FUN_00431840, Scr_Free, ScriptString_Release; an SEH frame
void BroLvl_prologue_RunOn_439E70(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00439E70 push 0xFFFFFFFF
    Push(c, 0x33C89Fu);  // 00439E72 push 0x33C89F
    c.eax = R32(c.fs_base);  // 00439E77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00439E7D push eax
    W32(c.fs_base, c.esp);  // 00439E7E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x3Cu;  // 00439E85 sub esp, 0x3C
    Push(c, c.ebx);  // 00439E88 push ebx
    Push(c, c.ebp);  // 00439E89 push ebp
    Push(c, c.esi);  // 00439E8A push esi
    Push(c, c.edi);  // 00439E8B push edi
    c.ebx = 0u;  // 00439E8C xor ebx, ebx
    c.edi = 0u;  // 00439E8E xor edi, edi
    W32(c.esp + 0x54u, c.ebx);  // 00439E90 mov [esp+0x54], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00439E94 mov [esp+0x1C], edi
    W32(c.esp + 0x20u, c.ebx);  // 00439E98 mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 00439E9C mov [esp+0x24], ebx
    W32(c.esp + 0x10u, c.ebx);  // 00439EA0 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 00439EA4 mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 00439EA8 mov [esp+0x18], ebx
    c.ebp = 0u;  // 00439EAC xor ebp, ebp
    W32(c.esp + 0x34u, c.ebp);  // 00439EAE mov [esp+0x34], ebp
    W32(c.esp + 0x38u, c.ebx);  // 00439EB2 mov [esp+0x38], ebx
    W32(c.esp + 0x3Cu, c.ebx);  // 00439EB6 mov [esp+0x3C], ebx
    W32(c.esp + 0x28u, c.ebx);  // 00439EBA mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 00439EBE mov [esp+0x2C], ebx
    W32(c.esp + 0x30u, c.ebx);  // 00439EC2 mov [esp+0x30], ebx
    c.eax = c.esp + 0x64u;  // 00439EC6 lea eax, [esp+0x64]
    Push(c, 0x82E058u);  // 00439ECA push 0x82E058
    Push(c, c.eax);  // 00439ECF push eax
    W8(c.esp + 0x5Cu, uint8_t(0x4u));  // 00439ED0 mov byte ptr [esp+0x5C], 0x04
    CallAt(c, 0x0011D7C0, 0x00439EDA);  // 00439ED5 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00439EDA add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0043ADD7;  // 00439EDF jz 0x0043ADD7
    LoadSS(c, 0, R32(0x7F70C4u));  // 00439EE5 movss xmm0, dword ptr [0x007F70C4]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00439EED movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F70C0u));  // 00439EF3 movss xmm0, dword ptr [0x007F70C0]
    Push(c, 0x4u);  // 00439EFB push 0x04
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00439EFD movss [esp+0x48], xmm0
    LoadSS(c, 0, R32(0x7F70BCu));  // 00439F03 movss xmm0, dword ptr [0x007F70BC]
    c.ebp = 0x1u;  // 00439F0B mov ebp, 0x01
    Push(c, c.ebp);  // 00439F10 push ebp
    c.ecx = c.esp + 0x24u;  // 00439F11 lea ecx, [esp+0x24]
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00439F15 movss [esp+0x50], xmm0
    CallAt(c, 0x0045CDE0, 0x00439F20);  // 00439F1B call 0x0045CDE0
    c.edi = R32(c.esp + 0x1Cu);  // 00439F20 mov edi, [esp+0x1C]
    c.edx = R32(c.esp + 0x40u);  // 00439F24 mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 00439F28 mov eax, [esp+0x44]
    c.ecx = c.edi;  // 00439F2C mov ecx, edi
    W32(c.ecx, c.edx);  // 00439F2E mov [ecx], edx
    c.edx = R32(c.esp + 0x48u);  // 00439F30 mov edx, [esp+0x48]
    W32(c.ecx + 0x4u, c.eax);  // 00439F34 mov [ecx+0x04], eax
    Push(c, 0x4u);  // 00439F37 push 0x04
    W32(c.ecx + 0x8u, c.edx);  // 00439F39 mov [ecx+0x08], edx
    Push(c, c.ebp);  // 00439F3C push ebp
    c.ecx = c.esp + 0x18u;  // 00439F3D lea ecx, [esp+0x18]
    CallAt(c, 0x0045C620, 0x00439F46);  // 00439F41 call 0x0045C620
    LoadSS(c, 0, R32(0x7F70B8u));  // 00439F46 movss xmm0, dword ptr [0x007F70B8]
    ua = R32(c.esp + 0x24u); ub = c.ebp;
    c.esi = R32(c.esp + 0x10u);  // 00439F52 mov esi, [esp+0x10]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00439F56 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F70B4u));  // 00439F5C movss xmm0, dword ptr [0x007F70B4]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00439F64 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F70B0u));  // 00439F6A movss xmm0, dword ptr [0x007F70B0]
    W32(c.esi, 0x33AA34u);  // 00439F72 mov dword ptr [esi], 0x33AA34
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00439F78 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 00439F7E jnbe 0x00439F91
        Push(c, 0x5u);  // 00439F80 push 0x05
        Push(c, 0x2u);  // 00439F82 push 0x02
        c.ecx = c.esp + 0x24u;  // 00439F84 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x00439F8D);  // 00439F88 call 0x0045CDE0
        c.edi = R32(c.esp + 0x1Cu);  // 00439F8D mov edi, [esp+0x1C]
    }
    c.eax = R32(c.esp + 0x40u);  // 00439F91 mov eax, [esp+0x40]
    c.ecx = R32(c.esp + 0x44u);  // 00439F95 mov ecx, [esp+0x44]
    c.edx = R32(c.esp + 0x48u);  // 00439F99 mov edx, [esp+0x48]
    W32(c.edi + 0xCu, c.eax);  // 00439F9D mov [edi+0x0C], eax
    ua = R32(c.esp + 0x18u); ub = c.ebp;
    W32(c.edi + 0x10u, c.ecx);  // 00439FA4 mov [edi+0x10], ecx
    W32(c.edi + 0x14u, c.edx);  // 00439FA7 mov [edi+0x14], edx
    if (ua <= ub) {  // 00439FAA jnbe 0x00439FBD
        Push(c, 0x5u);  // 00439FAC push 0x05
        Push(c, 0x2u);  // 00439FAE push 0x02
        c.ecx = c.esp + 0x18u;  // 00439FB0 lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x00439FB9);  // 00439FB4 call 0x0045C620
        c.esi = R32(c.esp + 0x10u);  // 00439FB9 mov esi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F70ACu));  // 00439FBD movss xmm0, dword ptr [0x007F70AC]
    ua = R32(c.esp + 0x24u); ub = 0x2u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00439FCA movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F70A8u));  // 00439FD0 movss xmm0, dword ptr [0x007F70A8]
    c.ebp = 0x6488A13u;  // 00439FD8 mov ebp, 0x6488A13
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00439FDD movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F70A4u));  // 00439FE3 movss xmm0, dword ptr [0x007F70A4]
    W32(c.esi + 0x4u, c.ebp);  // 00439FEB mov [esi+0x04], ebp
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00439FEE movss [esp+0x48], xmm0
    if (ua <= ub) {  // 00439FF4 jnbe 0x0043A007
        Push(c, 0x6u);  // 00439FF6 push 0x06
        Push(c, 0x3u);  // 00439FF8 push 0x03
        c.ecx = c.esp + 0x24u;  // 00439FFA lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x0043A003);  // 00439FFE call 0x0045CDE0
        c.edi = R32(c.esp + 0x1Cu);  // 0043A003 mov edi, [esp+0x1C]
    }
    c.eax = R32(c.esp + 0x40u);  // 0043A007 mov eax, [esp+0x40]
    c.ecx = R32(c.esp + 0x44u);  // 0043A00B mov ecx, [esp+0x44]
    c.edx = R32(c.esp + 0x48u);  // 0043A00F mov edx, [esp+0x48]
    W32(c.edi + 0x18u, c.eax);  // 0043A013 mov [edi+0x18], eax
    ua = R32(c.esp + 0x18u); ub = 0x2u;
    W32(c.edi + 0x1Cu, c.ecx);  // 0043A01B mov [edi+0x1C], ecx
    W32(c.edi + 0x20u, c.edx);  // 0043A01E mov [edi+0x20], edx
    if (ua <= ub) {  // 0043A021 jnbe 0x0043A034
        Push(c, 0x6u);  // 0043A023 push 0x06
        Push(c, 0x3u);  // 0043A025 push 0x03
        c.ecx = c.esp + 0x18u;  // 0043A027 lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x0043A030);  // 0043A02B call 0x0045C620
        c.esi = R32(c.esp + 0x10u);  // 0043A030 mov esi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F70A0u));  // 0043A034 movss xmm0, dword ptr [0x007F70A0]
    ua = R32(c.esp + 0x24u); ub = 0x3u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043A041 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F709Cu));  // 0043A047 movss xmm0, dword ptr [0x007F709C]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043A04F movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F7098u));  // 0043A055 movss xmm0, dword ptr [0x007F7098]
    W32(c.esi + 0x8u, c.ebp);  // 0043A05D mov [esi+0x08], ebp
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043A060 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043A066 jnbe 0x0043A079
        Push(c, 0x7u);  // 0043A068 push 0x07
        Push(c, 0x4u);  // 0043A06A push 0x04
        c.ecx = c.esp + 0x24u;  // 0043A06C lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x0043A075);  // 0043A070 call 0x0045CDE0
        c.edi = R32(c.esp + 0x1Cu);  // 0043A075 mov edi, [esp+0x1C]
    }
    c.eax = R32(c.esp + 0x40u);  // 0043A079 mov eax, [esp+0x40]
    c.ecx = R32(c.esp + 0x44u);  // 0043A07D mov ecx, [esp+0x44]
    c.edx = R32(c.esp + 0x48u);  // 0043A081 mov edx, [esp+0x48]
    W32(c.edi + 0x24u, c.eax);  // 0043A085 mov [edi+0x24], eax
    ua = R32(c.esp + 0x18u); ub = 0x3u;
    W32(c.edi + 0x28u, c.ecx);  // 0043A08D mov [edi+0x28], ecx
    W32(c.edi + 0x2Cu, c.edx);  // 0043A090 mov [edi+0x2C], edx
    if (ua <= ub) {  // 0043A093 jnbe 0x0043A0A6
        Push(c, 0x7u);  // 0043A095 push 0x07
        Push(c, 0x4u);  // 0043A097 push 0x04
        c.ecx = c.esp + 0x18u;  // 0043A099 lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x0043A0A2);  // 0043A09D call 0x0045C620
        c.esi = R32(c.esp + 0x10u);  // 0043A0A2 mov esi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F7094u));  // 0043A0A6 movss xmm0, dword ptr [0x007F7094]
    ua = R32(c.esp + 0x24u); ub = 0x4u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043A0B3 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F7090u));  // 0043A0B9 movss xmm0, dword ptr [0x007F7090]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043A0C1 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F708Cu));  // 0043A0C7 movss xmm0, dword ptr [0x007F708C]
    W32(c.esi + 0xCu, c.ebp);  // 0043A0CF mov [esi+0x0C], ebp
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043A0D2 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043A0D8 jnbe 0x0043A0EB
        Push(c, 0x8u);  // 0043A0DA push 0x08
        Push(c, 0x5u);  // 0043A0DC push 0x05
        c.ecx = c.esp + 0x24u;  // 0043A0DE lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x0043A0E7);  // 0043A0E2 call 0x0045CDE0
        c.edi = R32(c.esp + 0x1Cu);  // 0043A0E7 mov edi, [esp+0x1C]
    }
    c.eax = R32(c.esp + 0x40u);  // 0043A0EB mov eax, [esp+0x40]
    c.ecx = R32(c.esp + 0x44u);  // 0043A0EF mov ecx, [esp+0x44]
    c.edx = R32(c.esp + 0x48u);  // 0043A0F3 mov edx, [esp+0x48]
    W32(c.edi + 0x30u, c.eax);  // 0043A0F7 mov [edi+0x30], eax
    ua = R32(c.esp + 0x18u); ub = 0x4u;
    W32(c.edi + 0x34u, c.ecx);  // 0043A0FF mov [edi+0x34], ecx
    W32(c.edi + 0x38u, c.edx);  // 0043A102 mov [edi+0x38], edx
    if (ua <= ub) {  // 0043A105 jnbe 0x0043A118
        Push(c, 0x8u);  // 0043A107 push 0x08
        Push(c, 0x5u);  // 0043A109 push 0x05
        c.ecx = c.esp + 0x18u;  // 0043A10B lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x0043A114);  // 0043A10F call 0x0045C620
        c.esi = R32(c.esp + 0x10u);  // 0043A114 mov esi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F7088u));  // 0043A118 movss xmm0, dword ptr [0x007F7088]
    ua = R32(c.esp + 0x24u); ub = 0x5u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043A125 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F7084u));  // 0043A12B movss xmm0, dword ptr [0x007F7084]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043A133 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F7080u));  // 0043A139 movss xmm0, dword ptr [0x007F7080]
    W32(c.esi + 0x10u, c.ebp);  // 0043A141 mov [esi+0x10], ebp
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043A144 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043A14A jnbe 0x0043A15D
        Push(c, 0x9u);  // 0043A14C push 0x09
        Push(c, 0x6u);  // 0043A14E push 0x06
        c.ecx = c.esp + 0x24u;  // 0043A150 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x0043A159);  // 0043A154 call 0x0045CDE0
        c.edi = R32(c.esp + 0x1Cu);  // 0043A159 mov edi, [esp+0x1C]
    }
    c.eax = R32(c.esp + 0x40u);  // 0043A15D mov eax, [esp+0x40]
    c.ecx = R32(c.esp + 0x44u);  // 0043A161 mov ecx, [esp+0x44]
    c.edx = R32(c.esp + 0x48u);  // 0043A165 mov edx, [esp+0x48]
    W32(c.edi + 0x3Cu, c.eax);  // 0043A169 mov [edi+0x3C], eax
    ua = R32(c.esp + 0x18u); ub = 0x5u;
    W32(c.edi + 0x40u, c.ecx);  // 0043A171 mov [edi+0x40], ecx
    W32(c.edi + 0x44u, c.edx);  // 0043A174 mov [edi+0x44], edx
    if (ua <= ub) {  // 0043A177 jnbe 0x0043A18A
        Push(c, 0x9u);  // 0043A179 push 0x09
        Push(c, 0x6u);  // 0043A17B push 0x06
        c.ecx = c.esp + 0x18u;  // 0043A17D lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x0043A186);  // 0043A181 call 0x0045C620
        c.esi = R32(c.esp + 0x10u);  // 0043A186 mov esi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F707Cu));  // 0043A18A movss xmm0, dword ptr [0x007F707C]
    ua = R32(c.esp + 0x24u); ub = 0x6u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043A197 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F7078u));  // 0043A19D movss xmm0, dword ptr [0x007F7078]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043A1A5 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F7074u));  // 0043A1AB movss xmm0, dword ptr [0x007F7074]
    W32(c.esi + 0x14u, c.ebp);  // 0043A1B3 mov [esi+0x14], ebp
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043A1B6 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043A1BC jnbe 0x0043A1CF
        Push(c, 0xAu);  // 0043A1BE push 0x0A
        Push(c, 0x7u);  // 0043A1C0 push 0x07
        c.ecx = c.esp + 0x24u;  // 0043A1C2 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x0043A1CB);  // 0043A1C6 call 0x0045CDE0
        c.edi = R32(c.esp + 0x1Cu);  // 0043A1CB mov edi, [esp+0x1C]
    }
    c.eax = R32(c.esp + 0x40u);  // 0043A1CF mov eax, [esp+0x40]
    c.ecx = R32(c.esp + 0x44u);  // 0043A1D3 mov ecx, [esp+0x44]
    c.edx = R32(c.esp + 0x48u);  // 0043A1D7 mov edx, [esp+0x48]
    W32(c.edi + 0x48u, c.eax);  // 0043A1DB mov [edi+0x48], eax
    ua = R32(c.esp + 0x18u); ub = 0x6u;
    W32(c.edi + 0x4Cu, c.ecx);  // 0043A1E3 mov [edi+0x4C], ecx
    W32(c.edi + 0x50u, c.edx);  // 0043A1E6 mov [edi+0x50], edx
    if (ua <= ub) {  // 0043A1E9 jnbe 0x0043A1FC
        Push(c, 0xAu);  // 0043A1EB push 0x0A
        Push(c, 0x7u);  // 0043A1ED push 0x07
        c.ecx = c.esp + 0x18u;  // 0043A1EF lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x0043A1F8);  // 0043A1F3 call 0x0045C620
        c.esi = R32(c.esp + 0x10u);  // 0043A1F8 mov esi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F7070u));  // 0043A1FC movss xmm0, dword ptr [0x007F7070]
    ua = R32(c.esp + 0x24u); ub = 0x7u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043A209 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F706Cu));  // 0043A20F movss xmm0, dword ptr [0x007F706C]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043A217 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F7068u));  // 0043A21D movss xmm0, dword ptr [0x007F7068]
    W32(c.esi + 0x18u, c.ebp);  // 0043A225 mov [esi+0x18], ebp
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043A228 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043A22E jnbe 0x0043A241
        Push(c, 0xBu);  // 0043A230 push 0x0B
        Push(c, 0x8u);  // 0043A232 push 0x08
        c.ecx = c.esp + 0x24u;  // 0043A234 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x0043A23D);  // 0043A238 call 0x0045CDE0
        c.edi = R32(c.esp + 0x1Cu);  // 0043A23D mov edi, [esp+0x1C]
    }
    c.eax = R32(c.esp + 0x40u);  // 0043A241 mov eax, [esp+0x40]
    c.ecx = R32(c.esp + 0x44u);  // 0043A245 mov ecx, [esp+0x44]
    c.edx = R32(c.esp + 0x48u);  // 0043A249 mov edx, [esp+0x48]
    W32(c.edi + 0x54u, c.eax);  // 0043A24D mov [edi+0x54], eax
    ua = R32(c.esp + 0x18u); ub = 0x7u;
    W32(c.edi + 0x58u, c.ecx);  // 0043A255 mov [edi+0x58], ecx
    W32(c.edi + 0x5Cu, c.edx);  // 0043A258 mov [edi+0x5C], edx
    if (ua <= ub) {  // 0043A25B jnbe 0x0043A26E
        Push(c, 0xBu);  // 0043A25D push 0x0B
        Push(c, 0x8u);  // 0043A25F push 0x08
        c.ecx = c.esp + 0x18u;  // 0043A261 lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x0043A26A);  // 0043A265 call 0x0045C620
        c.esi = R32(c.esp + 0x10u);  // 0043A26A mov esi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F7064u));  // 0043A26E movss xmm0, dword ptr [0x007F7064]
    ua = R32(c.esp + 0x24u); ub = 0x8u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043A27B movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F7060u));  // 0043A281 movss xmm0, dword ptr [0x007F7060]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043A289 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F705Cu));  // 0043A28F movss xmm0, dword ptr [0x007F705C]
    W32(c.esi + 0x1Cu, c.ebp);  // 0043A297 mov [esi+0x1C], ebp
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043A29A movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043A2A0 jnbe 0x0043A2B3
        Push(c, 0xCu);  // 0043A2A2 push 0x0C
        Push(c, 0x9u);  // 0043A2A4 push 0x09
        c.ecx = c.esp + 0x24u;  // 0043A2A6 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x0043A2AF);  // 0043A2AA call 0x0045CDE0
        c.edi = R32(c.esp + 0x1Cu);  // 0043A2AF mov edi, [esp+0x1C]
    }
    c.eax = R32(c.esp + 0x40u);  // 0043A2B3 mov eax, [esp+0x40]
    c.ecx = R32(c.esp + 0x44u);  // 0043A2B7 mov ecx, [esp+0x44]
    c.edx = R32(c.esp + 0x48u);  // 0043A2BB mov edx, [esp+0x48]
    W32(c.edi + 0x60u, c.eax);  // 0043A2BF mov [edi+0x60], eax
    ua = R32(c.esp + 0x18u); ub = 0x8u;
    W32(c.edi + 0x64u, c.ecx);  // 0043A2C7 mov [edi+0x64], ecx
    W32(c.edi + 0x68u, c.edx);  // 0043A2CA mov [edi+0x68], edx
    if (ua <= ub) {  // 0043A2CD jnbe 0x0043A2E0
        Push(c, 0xCu);  // 0043A2CF push 0x0C
        Push(c, 0x9u);  // 0043A2D1 push 0x09
        c.ecx = c.esp + 0x18u;  // 0043A2D3 lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x0043A2DC);  // 0043A2D7 call 0x0045C620
        c.esi = R32(c.esp + 0x10u);  // 0043A2DC mov esi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F7058u));  // 0043A2E0 movss xmm0, dword ptr [0x007F7058]
    ua = R32(c.esp + 0x24u); ub = 0x9u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043A2ED movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F7054u));  // 0043A2F3 movss xmm0, dword ptr [0x007F7054]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043A2FB movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F7050u));  // 0043A301 movss xmm0, dword ptr [0x007F7050]
    W32(c.esi + 0x20u, c.ebp);  // 0043A309 mov [esi+0x20], ebp
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043A30C movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043A312 jnbe 0x0043A325
        Push(c, 0xDu);  // 0043A314 push 0x0D
        Push(c, 0xAu);  // 0043A316 push 0x0A
        c.ecx = c.esp + 0x24u;  // 0043A318 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x0043A321);  // 0043A31C call 0x0045CDE0
        c.edi = R32(c.esp + 0x1Cu);  // 0043A321 mov edi, [esp+0x1C]
    }
    c.eax = R32(c.esp + 0x40u);  // 0043A325 mov eax, [esp+0x40]
    c.ecx = R32(c.esp + 0x44u);  // 0043A329 mov ecx, [esp+0x44]
    c.edx = R32(c.esp + 0x48u);  // 0043A32D mov edx, [esp+0x48]
    W32(c.edi + 0x6Cu, c.eax);  // 0043A331 mov [edi+0x6C], eax
    ua = R32(c.esp + 0x18u); ub = 0x9u;
    W32(c.edi + 0x70u, c.ecx);  // 0043A339 mov [edi+0x70], ecx
    W32(c.edi + 0x74u, c.edx);  // 0043A33C mov [edi+0x74], edx
    if (ua <= ub) {  // 0043A33F jnbe 0x0043A352
        Push(c, 0xDu);  // 0043A341 push 0x0D
        Push(c, 0xAu);  // 0043A343 push 0x0A
        c.ecx = c.esp + 0x18u;  // 0043A345 lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x0043A34E);  // 0043A349 call 0x0045C620
        c.esi = R32(c.esp + 0x10u);  // 0043A34E mov esi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F704Cu));  // 0043A352 movss xmm0, dword ptr [0x007F704C]
    ua = R32(c.esp + 0x24u); ub = 0xAu;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043A35F movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F7048u));  // 0043A365 movss xmm0, dword ptr [0x007F7048]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043A36D movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F7044u));  // 0043A373 movss xmm0, dword ptr [0x007F7044]
    W32(c.esi + 0x24u, c.ebp);  // 0043A37B mov [esi+0x24], ebp
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043A37E movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043A384 jnbe 0x0043A397
        Push(c, 0xEu);  // 0043A386 push 0x0E
        Push(c, 0xBu);  // 0043A388 push 0x0B
        c.ecx = c.esp + 0x24u;  // 0043A38A lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x0043A393);  // 0043A38E call 0x0045CDE0
        c.edi = R32(c.esp + 0x1Cu);  // 0043A393 mov edi, [esp+0x1C]
    }
    c.eax = R32(c.esp + 0x40u);  // 0043A397 mov eax, [esp+0x40]
    c.ecx = R32(c.esp + 0x44u);  // 0043A39B mov ecx, [esp+0x44]
    c.edx = R32(c.esp + 0x48u);  // 0043A39F mov edx, [esp+0x48]
    W32(c.edi + 0x78u, c.eax);  // 0043A3A3 mov [edi+0x78], eax
    ua = R32(c.esp + 0x18u); ub = 0xAu;
    W32(c.edi + 0x7Cu, c.ecx);  // 0043A3AB mov [edi+0x7C], ecx
    W32(c.edi + 0x80u, c.edx);  // 0043A3AE mov [edi+0x80], edx
    if (ua <= ub) {  // 0043A3B4 jnbe 0x0043A3C7
        Push(c, 0xEu);  // 0043A3B6 push 0x0E
        Push(c, 0xBu);  // 0043A3B8 push 0x0B
        c.ecx = c.esp + 0x18u;  // 0043A3BA lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x0043A3C3);  // 0043A3BE call 0x0045C620
        c.esi = R32(c.esp + 0x10u);  // 0043A3C3 mov esi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F7040u));  // 0043A3C7 movss xmm0, dword ptr [0x007F7040]
    ua = R32(c.esp + 0x24u); ub = 0xBu;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043A3D4 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F703Cu));  // 0043A3DA movss xmm0, dword ptr [0x007F703C]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043A3E2 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F7038u));  // 0043A3E8 movss xmm0, dword ptr [0x007F7038]
    W32(c.esi + 0x28u, c.ebp);  // 0043A3F0 mov [esi+0x28], ebp
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043A3F3 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043A3F9 jnbe 0x0043A40C
        Push(c, 0xFu);  // 0043A3FB push 0x0F
        Push(c, 0xCu);  // 0043A3FD push 0x0C
        c.ecx = c.esp + 0x24u;  // 0043A3FF lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x0043A408);  // 0043A403 call 0x0045CDE0
        c.edi = R32(c.esp + 0x1Cu);  // 0043A408 mov edi, [esp+0x1C]
    }
    c.eax = R32(c.esp + 0x40u);  // 0043A40C mov eax, [esp+0x40]
    c.ecx = R32(c.esp + 0x44u);  // 0043A410 mov ecx, [esp+0x44]
    c.edx = R32(c.esp + 0x48u);  // 0043A414 mov edx, [esp+0x48]
    W32(c.edi + 0x84u, c.eax);  // 0043A418 mov [edi+0x84], eax
    ua = R32(c.esp + 0x18u); ub = 0xBu;
    W32(c.edi + 0x88u, c.ecx);  // 0043A423 mov [edi+0x88], ecx
    W32(c.edi + 0x8Cu, c.edx);  // 0043A429 mov [edi+0x8C], edx
    if (ua <= ub) {  // 0043A42F jnbe 0x0043A442
        Push(c, 0xFu);  // 0043A431 push 0x0F
        Push(c, 0xCu);  // 0043A433 push 0x0C
        c.ecx = c.esp + 0x18u;  // 0043A435 lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x0043A43E);  // 0043A439 call 0x0045C620
        c.esi = R32(c.esp + 0x10u);  // 0043A43E mov esi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F7034u));  // 0043A442 movss xmm0, dword ptr [0x007F7034]
    ua = R32(c.esp + 0x24u); ub = 0xCu;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043A44F movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F7030u));  // 0043A455 movss xmm0, dword ptr [0x007F7030]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043A45D movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F702Cu));  // 0043A463 movss xmm0, dword ptr [0x007F702C]
    W32(c.esi + 0x2Cu, c.ebp);  // 0043A46B mov [esi+0x2C], ebp
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043A46E movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043A474 jnbe 0x0043A487
        Push(c, 0x10u);  // 0043A476 push 0x10
        Push(c, 0xDu);  // 0043A478 push 0x0D
        c.ecx = c.esp + 0x24u;  // 0043A47A lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x0043A483);  // 0043A47E call 0x0045CDE0
        c.edi = R32(c.esp + 0x1Cu);  // 0043A483 mov edi, [esp+0x1C]
    }
    c.eax = R32(c.esp + 0x40u);  // 0043A487 mov eax, [esp+0x40]
    c.ecx = R32(c.esp + 0x44u);  // 0043A48B mov ecx, [esp+0x44]
    c.edx = R32(c.esp + 0x48u);  // 0043A48F mov edx, [esp+0x48]
    W32(c.edi + 0x90u, c.eax);  // 0043A493 mov [edi+0x90], eax
    ua = R32(c.esp + 0x18u); ub = 0xCu;
    W32(c.edi + 0x94u, c.ecx);  // 0043A49E mov [edi+0x94], ecx
    W32(c.edi + 0x98u, c.edx);  // 0043A4A4 mov [edi+0x98], edx
    if (ua <= ub) {  // 0043A4AA jnbe 0x0043A4BD
        Push(c, 0x10u);  // 0043A4AC push 0x10
        Push(c, 0xDu);  // 0043A4AE push 0x0D
        c.ecx = c.esp + 0x18u;  // 0043A4B0 lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x0043A4B9);  // 0043A4B4 call 0x0045C620
        c.esi = R32(c.esp + 0x10u);  // 0043A4B9 mov esi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F7028u));  // 0043A4BD movss xmm0, dword ptr [0x007F7028]
    ua = R32(c.esp + 0x24u); ub = 0xDu;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043A4CA movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F7024u));  // 0043A4D0 movss xmm0, dword ptr [0x007F7024]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043A4D8 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F7020u));  // 0043A4DE movss xmm0, dword ptr [0x007F7020]
    W32(c.esi + 0x30u, c.ebp);  // 0043A4E6 mov [esi+0x30], ebp
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043A4E9 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043A4EF jnbe 0x0043A502
        Push(c, 0x11u);  // 0043A4F1 push 0x11
        Push(c, 0xEu);  // 0043A4F3 push 0x0E
        c.ecx = c.esp + 0x24u;  // 0043A4F5 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x0043A4FE);  // 0043A4F9 call 0x0045CDE0
        c.edi = R32(c.esp + 0x1Cu);  // 0043A4FE mov edi, [esp+0x1C]
    }
    c.eax = R32(c.esp + 0x40u);  // 0043A502 mov eax, [esp+0x40]
    c.ecx = R32(c.esp + 0x44u);  // 0043A506 mov ecx, [esp+0x44]
    c.edx = R32(c.esp + 0x48u);  // 0043A50A mov edx, [esp+0x48]
    W32(c.edi + 0x9Cu, c.eax);  // 0043A50E mov [edi+0x9C], eax
    ua = R32(c.esp + 0x18u); ub = 0xDu;
    W32(c.edi + 0xA0u, c.ecx);  // 0043A519 mov [edi+0xA0], ecx
    W32(c.edi + 0xA4u, c.edx);  // 0043A51F mov [edi+0xA4], edx
    if (ua <= ub) {  // 0043A525 jnbe 0x0043A538
        Push(c, 0x11u);  // 0043A527 push 0x11
        Push(c, 0xEu);  // 0043A529 push 0x0E
        c.ecx = c.esp + 0x18u;  // 0043A52B lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x0043A534);  // 0043A52F call 0x0045C620
        c.esi = R32(c.esp + 0x10u);  // 0043A534 mov esi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F701Cu));  // 0043A538 movss xmm0, dword ptr [0x007F701C]
    ua = R32(c.esp + 0x24u); ub = 0xEu;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043A545 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F7018u));  // 0043A54B movss xmm0, dword ptr [0x007F7018]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043A553 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F7014u));  // 0043A559 movss xmm0, dword ptr [0x007F7014]
    W32(c.esi + 0x34u, c.ebp);  // 0043A561 mov [esi+0x34], ebp
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043A564 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043A56A jnbe 0x0043A57D
        Push(c, 0x12u);  // 0043A56C push 0x12
        Push(c, 0xFu);  // 0043A56E push 0x0F
        c.ecx = c.esp + 0x24u;  // 0043A570 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x0043A579);  // 0043A574 call 0x0045CDE0
        c.edi = R32(c.esp + 0x1Cu);  // 0043A579 mov edi, [esp+0x1C]
    }
    c.eax = R32(c.esp + 0x40u);  // 0043A57D mov eax, [esp+0x40]
    c.ecx = R32(c.esp + 0x44u);  // 0043A581 mov ecx, [esp+0x44]
    c.edx = R32(c.esp + 0x48u);  // 0043A585 mov edx, [esp+0x48]
    W32(c.edi + 0xA8u, c.eax);  // 0043A589 mov [edi+0xA8], eax
    ua = R32(c.esp + 0x18u); ub = 0xEu;
    W32(c.edi + 0xACu, c.ecx);  // 0043A594 mov [edi+0xAC], ecx
    W32(c.edi + 0xB0u, c.edx);  // 0043A59A mov [edi+0xB0], edx
    if (ua <= ub) {  // 0043A5A0 jnbe 0x0043A5B3
        Push(c, 0x12u);  // 0043A5A2 push 0x12
        Push(c, 0xFu);  // 0043A5A4 push 0x0F
        c.ecx = c.esp + 0x18u;  // 0043A5A6 lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x0043A5AF);  // 0043A5AA call 0x0045C620
        c.esi = R32(c.esp + 0x10u);  // 0043A5AF mov esi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F7010u));  // 0043A5B3 movss xmm0, dword ptr [0x007F7010]
    ua = R32(c.esp + 0x24u); ub = 0xFu;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043A5C0 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F700Cu));  // 0043A5C6 movss xmm0, dword ptr [0x007F700C]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043A5CE movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F7008u));  // 0043A5D4 movss xmm0, dword ptr [0x007F7008]
    W32(c.esi + 0x38u, 0xC91154CCu);  // 0043A5DC mov dword ptr [esi+0x38], 0xC91154CC
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043A5E3 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043A5E9 jnbe 0x0043A5FC
        Push(c, 0x13u);  // 0043A5EB push 0x13
        Push(c, 0x10u);  // 0043A5ED push 0x10
        c.ecx = c.esp + 0x24u;  // 0043A5EF lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x0043A5F8);  // 0043A5F3 call 0x0045CDE0
        c.edi = R32(c.esp + 0x1Cu);  // 0043A5F8 mov edi, [esp+0x1C]
    }
    c.eax = R32(c.esp + 0x40u);  // 0043A5FC mov eax, [esp+0x40]
    c.ecx = R32(c.esp + 0x44u);  // 0043A600 mov ecx, [esp+0x44]
    c.edx = R32(c.esp + 0x48u);  // 0043A604 mov edx, [esp+0x48]
    W32(c.edi + 0xB4u, c.eax);  // 0043A608 mov [edi+0xB4], eax
    ua = R32(c.esp + 0x18u); ub = 0xFu;
    W32(c.edi + 0xB8u, c.ecx);  // 0043A613 mov [edi+0xB8], ecx
    W32(c.edi + 0xBCu, c.edx);  // 0043A619 mov [edi+0xBC], edx
    if (ua <= ub) {  // 0043A61F jnbe 0x0043A632
        Push(c, 0x13u);  // 0043A621 push 0x13
        Push(c, 0x10u);  // 0043A623 push 0x10
        c.ecx = c.esp + 0x18u;  // 0043A625 lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x0043A62E);  // 0043A629 call 0x0045C620
        c.esi = R32(c.esp + 0x10u);  // 0043A62E mov esi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F7004u));  // 0043A632 movss xmm0, dword ptr [0x007F7004]
    ua = R32(c.esp + 0x24u); ub = 0x10u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043A63F movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F7000u));  // 0043A645 movss xmm0, dword ptr [0x007F7000]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043A64D movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6FFCu));  // 0043A653 movss xmm0, dword ptr [0x007F6FFC]
    W32(c.esi + 0x3Cu, 0x6E35C4Cu);  // 0043A65B mov dword ptr [esi+0x3C], 0x6E35C4C
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043A662 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043A668 jnbe 0x0043A67B
        Push(c, 0x14u);  // 0043A66A push 0x14
        Push(c, 0x11u);  // 0043A66C push 0x11
        c.ecx = c.esp + 0x24u;  // 0043A66E lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x0043A677);  // 0043A672 call 0x0045CDE0
        c.edi = R32(c.esp + 0x1Cu);  // 0043A677 mov edi, [esp+0x1C]
    }
    c.eax = R32(c.esp + 0x40u);  // 0043A67B mov eax, [esp+0x40]
    c.ecx = R32(c.esp + 0x44u);  // 0043A67F mov ecx, [esp+0x44]
    c.edx = R32(c.esp + 0x48u);  // 0043A683 mov edx, [esp+0x48]
    W32(c.edi + 0xC0u, c.eax);  // 0043A687 mov [edi+0xC0], eax
    ua = R32(c.esp + 0x18u); ub = 0x10u;
    W32(c.edi + 0xC4u, c.ecx);  // 0043A692 mov [edi+0xC4], ecx
    W32(c.edi + 0xC8u, c.edx);  // 0043A698 mov [edi+0xC8], edx
    if (ua > ub) {  // 0043A69E jbe 0x0043A6A5
        c.eax = c.esi + 0x40u;  // 0043A6A0 lea eax, [esi+0x40]
        goto loc_0043A6B9;  // 0043A6A3 jmp 0x0043A6B9
    }
    Push(c, 0x14u);  // 0043A6A5 push 0x14
    Push(c, 0x11u);  // 0043A6A7 push 0x11
    c.ecx = c.esp + 0x18u;  // 0043A6A9 lea ecx, [esp+0x18]
    CallAt(c, 0x0045C620, 0x0043A6B2);  // 0043A6AD call 0x0045C620
    c.eax = R32(c.esp + 0x10u);  // 0043A6B2 mov eax, [esp+0x10]
    c.eax = c.eax + 0x40u;  // 0043A6B6 add eax, 0x40
loc_0043A6B9:
    LoadSS(c, 0, R32(0x7F6FF8u));  // 0043A6B9 movss xmm0, dword ptr [0x007F6FF8]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043A6C1 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6FF4u));  // 0043A6C7 movss xmm0, dword ptr [0x007F6FF4]
    Push(c, 0x4u);  // 0043A6CF push 0x04
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043A6D1 movss [esp+0x48], xmm0
    LoadSS(c, 0, R32(0x7F6FF0u));  // 0043A6D7 movss xmm0, dword ptr [0x007F6FF0]
    Push(c, 0x1u);  // 0043A6DF push 0x01
    c.ecx = c.esp + 0x3Cu;  // 0043A6E1 lea ecx, [esp+0x3C]
    W32(c.eax, 0x6488A13u);  // 0043A6E5 mov dword ptr [eax], 0x6488A13
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0043A6EB movss [esp+0x50], xmm0
    CallAt(c, 0x0045CDE0, 0x0043A6F6);  // 0043A6F1 call 0x0045CDE0
    c.ebp = R32(c.esp + 0x34u);  // 0043A6F6 mov ebp, [esp+0x34]
    c.ecx = R32(c.esp + 0x40u);  // 0043A6FA mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 0043A6FE mov edx, [esp+0x44]
    c.eax = c.ebp;  // 0043A702 mov eax, ebp
    W32(c.eax, c.ecx);  // 0043A704 mov [eax], ecx
    c.ecx = R32(c.esp + 0x48u);  // 0043A706 mov ecx, [esp+0x48]
    W32(c.eax + 0x4u, c.edx);  // 0043A70A mov [eax+0x04], edx
    Push(c, 0x4u);  // 0043A70D push 0x04
    W32(c.eax + 0x8u, c.ecx);  // 0043A70F mov [eax+0x08], ecx
    Push(c, 0x1u);  // 0043A712 push 0x01
    c.ecx = c.esp + 0x30u;  // 0043A714 lea ecx, [esp+0x30]
    CallAt(c, 0x0045C620, 0x0043A71D);  // 0043A718 call 0x0045C620
    LoadSS(c, 0, R32(0x7F6FECu));  // 0043A71D movss xmm0, dword ptr [0x007F6FEC]
    ua = R32(c.esp + 0x3Cu); ub = 0x1u;
    c.esi = R32(c.esp + 0x28u);  // 0043A72A mov esi, [esp+0x28]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043A72E movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6FE8u));  // 0043A734 movss xmm0, dword ptr [0x007F6FE8]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043A73C movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6FE4u));  // 0043A742 movss xmm0, dword ptr [0x007F6FE4]
    W32(c.esi, 0x6488A13u);  // 0043A74A mov dword ptr [esi], 0x6488A13
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043A750 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043A756 jnbe 0x0043A769
        Push(c, 0x5u);  // 0043A758 push 0x05
        Push(c, 0x2u);  // 0043A75A push 0x02
        c.ecx = c.esp + 0x3Cu;  // 0043A75C lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x0043A765);  // 0043A760 call 0x0045CDE0
        c.ebp = R32(c.esp + 0x34u);  // 0043A765 mov ebp, [esp+0x34]
    }
    c.edx = R32(c.esp + 0x40u);  // 0043A769 mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 0043A76D mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 0043A771 mov ecx, [esp+0x48]
    W32(c.ebp + 0xCu, c.edx);  // 0043A775 mov [ebp+0x0C], edx
    W32(c.ebp + 0x10u, c.eax);  // 0043A778 mov [ebp+0x10], eax
    ua = R32(c.esp + 0x30u); ub = 0x1u;
    W32(c.ebp + 0x14u, c.ecx);  // 0043A780 mov [ebp+0x14], ecx
    if (ua <= ub) {  // 0043A783 jnbe 0x0043A796
        Push(c, 0x5u);  // 0043A785 push 0x05
        Push(c, 0x2u);  // 0043A787 push 0x02
        c.ecx = c.esp + 0x30u;  // 0043A789 lea ecx, [esp+0x30]
        CallAt(c, 0x0045C620, 0x0043A792);  // 0043A78D call 0x0045C620
        c.esi = R32(c.esp + 0x28u);  // 0043A792 mov esi, [esp+0x28]
    }
    LoadSS(c, 0, R32(0x7F6FE0u));  // 0043A796 movss xmm0, dword ptr [0x007F6FE0]
    ua = R32(c.esp + 0x3Cu); ub = 0x2u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043A7A3 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6FDCu));  // 0043A7A9 movss xmm0, dword ptr [0x007F6FDC]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043A7B1 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6FD8u));  // 0043A7B7 movss xmm0, dword ptr [0x007F6FD8]
    W32(c.esi + 0x4u, 0x6488A13u);  // 0043A7BF mov dword ptr [esi+0x04], 0x6488A13
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043A7C6 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043A7CC jnbe 0x0043A7DF
        Push(c, 0x6u);  // 0043A7CE push 0x06
        Push(c, 0x3u);  // 0043A7D0 push 0x03
        c.ecx = c.esp + 0x3Cu;  // 0043A7D2 lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x0043A7DB);  // 0043A7D6 call 0x0045CDE0
        c.ebp = R32(c.esp + 0x34u);  // 0043A7DB mov ebp, [esp+0x34]
    }
    c.edx = R32(c.esp + 0x40u);  // 0043A7DF mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 0043A7E3 mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 0043A7E7 mov ecx, [esp+0x48]
    W32(c.ebp + 0x18u, c.edx);  // 0043A7EB mov [ebp+0x18], edx
    W32(c.ebp + 0x1Cu, c.eax);  // 0043A7EE mov [ebp+0x1C], eax
    ua = R32(c.esp + 0x30u); ub = 0x2u;
    W32(c.ebp + 0x20u, c.ecx);  // 0043A7F6 mov [ebp+0x20], ecx
    if (ua <= ub) {  // 0043A7F9 jnbe 0x0043A80C
        Push(c, 0x6u);  // 0043A7FB push 0x06
        Push(c, 0x3u);  // 0043A7FD push 0x03
        c.ecx = c.esp + 0x30u;  // 0043A7FF lea ecx, [esp+0x30]
        CallAt(c, 0x0045C620, 0x0043A808);  // 0043A803 call 0x0045C620
        c.esi = R32(c.esp + 0x28u);  // 0043A808 mov esi, [esp+0x28]
    }
    LoadSS(c, 0, R32(0x7F6FD4u));  // 0043A80C movss xmm0, dword ptr [0x007F6FD4]
    ua = R32(c.esp + 0x3Cu); ub = 0x3u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043A819 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6FD0u));  // 0043A81F movss xmm0, dword ptr [0x007F6FD0]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043A827 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6FCCu));  // 0043A82D movss xmm0, dword ptr [0x007F6FCC]
    W32(c.esi + 0x8u, 0x6488A13u);  // 0043A835 mov dword ptr [esi+0x08], 0x6488A13
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043A83C movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043A842 jnbe 0x0043A855
        Push(c, 0x7u);  // 0043A844 push 0x07
        Push(c, 0x4u);  // 0043A846 push 0x04
        c.ecx = c.esp + 0x3Cu;  // 0043A848 lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x0043A851);  // 0043A84C call 0x0045CDE0
        c.ebp = R32(c.esp + 0x34u);  // 0043A851 mov ebp, [esp+0x34]
    }
    c.edx = R32(c.esp + 0x40u);  // 0043A855 mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 0043A859 mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 0043A85D mov ecx, [esp+0x48]
    W32(c.ebp + 0x24u, c.edx);  // 0043A861 mov [ebp+0x24], edx
    W32(c.ebp + 0x28u, c.eax);  // 0043A864 mov [ebp+0x28], eax
    ua = R32(c.esp + 0x30u); ub = 0x3u;
    W32(c.ebp + 0x2Cu, c.ecx);  // 0043A86C mov [ebp+0x2C], ecx
    if (ua <= ub) {  // 0043A86F jnbe 0x0043A882
        Push(c, 0x7u);  // 0043A871 push 0x07
        Push(c, 0x4u);  // 0043A873 push 0x04
        c.ecx = c.esp + 0x30u;  // 0043A875 lea ecx, [esp+0x30]
        CallAt(c, 0x0045C620, 0x0043A87E);  // 0043A879 call 0x0045C620
        c.esi = R32(c.esp + 0x28u);  // 0043A87E mov esi, [esp+0x28]
    }
    LoadSS(c, 0, R32(0x7F6FC8u));  // 0043A882 movss xmm0, dword ptr [0x007F6FC8]
    ua = R32(c.esp + 0x3Cu); ub = 0x4u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043A88F movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6FC4u));  // 0043A895 movss xmm0, dword ptr [0x007F6FC4]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043A89D movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6FC0u));  // 0043A8A3 movss xmm0, dword ptr [0x007F6FC0]
    W32(c.esi + 0xCu, 0x6488A13u);  // 0043A8AB mov dword ptr [esi+0x0C], 0x6488A13
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043A8B2 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043A8B8 jnbe 0x0043A8CB
        Push(c, 0x8u);  // 0043A8BA push 0x08
        Push(c, 0x5u);  // 0043A8BC push 0x05
        c.ecx = c.esp + 0x3Cu;  // 0043A8BE lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x0043A8C7);  // 0043A8C2 call 0x0045CDE0
        c.ebp = R32(c.esp + 0x34u);  // 0043A8C7 mov ebp, [esp+0x34]
    }
    c.edx = R32(c.esp + 0x40u);  // 0043A8CB mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 0043A8CF mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 0043A8D3 mov ecx, [esp+0x48]
    W32(c.ebp + 0x30u, c.edx);  // 0043A8D7 mov [ebp+0x30], edx
    W32(c.ebp + 0x34u, c.eax);  // 0043A8DA mov [ebp+0x34], eax
    ua = R32(c.esp + 0x30u); ub = 0x4u;
    W32(c.ebp + 0x38u, c.ecx);  // 0043A8E2 mov [ebp+0x38], ecx
    if (ua <= ub) {  // 0043A8E5 jnbe 0x0043A8F8
        Push(c, 0x8u);  // 0043A8E7 push 0x08
        Push(c, 0x5u);  // 0043A8E9 push 0x05
        c.ecx = c.esp + 0x30u;  // 0043A8EB lea ecx, [esp+0x30]
        CallAt(c, 0x0045C620, 0x0043A8F4);  // 0043A8EF call 0x0045C620
        c.esi = R32(c.esp + 0x28u);  // 0043A8F4 mov esi, [esp+0x28]
    }
    LoadSS(c, 0, R32(0x7F6FBCu));  // 0043A8F8 movss xmm0, dword ptr [0x007F6FBC]
    ua = R32(c.esp + 0x3Cu); ub = 0x5u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043A905 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6FB8u));  // 0043A90B movss xmm0, dword ptr [0x007F6FB8]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043A913 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6FB4u));  // 0043A919 movss xmm0, dword ptr [0x007F6FB4]
    W32(c.esi + 0x10u, 0x6488A13u);  // 0043A921 mov dword ptr [esi+0x10], 0x6488A13
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043A928 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043A92E jnbe 0x0043A941
        Push(c, 0x9u);  // 0043A930 push 0x09
        Push(c, 0x6u);  // 0043A932 push 0x06
        c.ecx = c.esp + 0x3Cu;  // 0043A934 lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x0043A93D);  // 0043A938 call 0x0045CDE0
        c.ebp = R32(c.esp + 0x34u);  // 0043A93D mov ebp, [esp+0x34]
    }
    c.edx = R32(c.esp + 0x40u);  // 0043A941 mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 0043A945 mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 0043A949 mov ecx, [esp+0x48]
    W32(c.ebp + 0x3Cu, c.edx);  // 0043A94D mov [ebp+0x3C], edx
    W32(c.ebp + 0x40u, c.eax);  // 0043A950 mov [ebp+0x40], eax
    ua = R32(c.esp + 0x30u); ub = 0x5u;
    W32(c.ebp + 0x44u, c.ecx);  // 0043A958 mov [ebp+0x44], ecx
    if (ua <= ub) {  // 0043A95B jnbe 0x0043A96E
        Push(c, 0x9u);  // 0043A95D push 0x09
        Push(c, 0x6u);  // 0043A95F push 0x06
        c.ecx = c.esp + 0x30u;  // 0043A961 lea ecx, [esp+0x30]
        CallAt(c, 0x0045C620, 0x0043A96A);  // 0043A965 call 0x0045C620
        c.esi = R32(c.esp + 0x28u);  // 0043A96A mov esi, [esp+0x28]
    }
    LoadSS(c, 0, R32(0x7F6FB0u));  // 0043A96E movss xmm0, dword ptr [0x007F6FB0]
    ua = R32(c.esp + 0x3Cu); ub = 0x6u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043A97B movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6FACu));  // 0043A981 movss xmm0, dword ptr [0x007F6FAC]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043A989 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6FA8u));  // 0043A98F movss xmm0, dword ptr [0x007F6FA8]
    W32(c.esi + 0x14u, 0x6488A13u);  // 0043A997 mov dword ptr [esi+0x14], 0x6488A13
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043A99E movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043A9A4 jnbe 0x0043A9B7
        Push(c, 0xAu);  // 0043A9A6 push 0x0A
        Push(c, 0x7u);  // 0043A9A8 push 0x07
        c.ecx = c.esp + 0x3Cu;  // 0043A9AA lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x0043A9B3);  // 0043A9AE call 0x0045CDE0
        c.ebp = R32(c.esp + 0x34u);  // 0043A9B3 mov ebp, [esp+0x34]
    }
    c.edx = R32(c.esp + 0x40u);  // 0043A9B7 mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 0043A9BB mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 0043A9BF mov ecx, [esp+0x48]
    W32(c.ebp + 0x48u, c.edx);  // 0043A9C3 mov [ebp+0x48], edx
    W32(c.ebp + 0x4Cu, c.eax);  // 0043A9C6 mov [ebp+0x4C], eax
    ua = R32(c.esp + 0x30u); ub = 0x6u;
    W32(c.ebp + 0x50u, c.ecx);  // 0043A9CE mov [ebp+0x50], ecx
    if (ua <= ub) {  // 0043A9D1 jnbe 0x0043A9E4
        Push(c, 0xAu);  // 0043A9D3 push 0x0A
        Push(c, 0x7u);  // 0043A9D5 push 0x07
        c.ecx = c.esp + 0x30u;  // 0043A9D7 lea ecx, [esp+0x30]
        CallAt(c, 0x0045C620, 0x0043A9E0);  // 0043A9DB call 0x0045C620
        c.esi = R32(c.esp + 0x28u);  // 0043A9E0 mov esi, [esp+0x28]
    }
    LoadSS(c, 0, R32(0x7F6FA4u));  // 0043A9E4 movss xmm0, dword ptr [0x007F6FA4]
    ua = R32(c.esp + 0x3Cu); ub = 0x7u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043A9F1 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6FA0u));  // 0043A9F7 movss xmm0, dword ptr [0x007F6FA0]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043A9FF movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6F9Cu));  // 0043AA05 movss xmm0, dword ptr [0x007F6F9C]
    W32(c.esi + 0x18u, 0x6488A13u);  // 0043AA0D mov dword ptr [esi+0x18], 0x6488A13
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043AA14 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043AA1A jnbe 0x0043AA2D
        Push(c, 0xBu);  // 0043AA1C push 0x0B
        Push(c, 0x8u);  // 0043AA1E push 0x08
        c.ecx = c.esp + 0x3Cu;  // 0043AA20 lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x0043AA29);  // 0043AA24 call 0x0045CDE0
        c.ebp = R32(c.esp + 0x34u);  // 0043AA29 mov ebp, [esp+0x34]
    }
    c.edx = R32(c.esp + 0x40u);  // 0043AA2D mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 0043AA31 mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 0043AA35 mov ecx, [esp+0x48]
    W32(c.ebp + 0x54u, c.edx);  // 0043AA39 mov [ebp+0x54], edx
    W32(c.ebp + 0x58u, c.eax);  // 0043AA3C mov [ebp+0x58], eax
    ua = R32(c.esp + 0x30u); ub = 0x7u;
    W32(c.ebp + 0x5Cu, c.ecx);  // 0043AA44 mov [ebp+0x5C], ecx
    if (ua <= ub) {  // 0043AA47 jnbe 0x0043AA5A
        Push(c, 0xBu);  // 0043AA49 push 0x0B
        Push(c, 0x8u);  // 0043AA4B push 0x08
        c.ecx = c.esp + 0x30u;  // 0043AA4D lea ecx, [esp+0x30]
        CallAt(c, 0x0045C620, 0x0043AA56);  // 0043AA51 call 0x0045C620
        c.esi = R32(c.esp + 0x28u);  // 0043AA56 mov esi, [esp+0x28]
    }
    LoadSS(c, 0, R32(0x7F6F98u));  // 0043AA5A movss xmm0, dword ptr [0x007F6F98]
    ua = R32(c.esp + 0x3Cu); ub = 0x8u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043AA67 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6F94u));  // 0043AA6D movss xmm0, dword ptr [0x007F6F94]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043AA75 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6F90u));  // 0043AA7B movss xmm0, dword ptr [0x007F6F90]
    W32(c.esi + 0x1Cu, 0x6488A13u);  // 0043AA83 mov dword ptr [esi+0x1C], 0x6488A13
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043AA8A movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043AA90 jnbe 0x0043AAA3
        Push(c, 0xCu);  // 0043AA92 push 0x0C
        Push(c, 0x9u);  // 0043AA94 push 0x09
        c.ecx = c.esp + 0x3Cu;  // 0043AA96 lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x0043AA9F);  // 0043AA9A call 0x0045CDE0
        c.ebp = R32(c.esp + 0x34u);  // 0043AA9F mov ebp, [esp+0x34]
    }
    c.edx = R32(c.esp + 0x40u);  // 0043AAA3 mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 0043AAA7 mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 0043AAAB mov ecx, [esp+0x48]
    W32(c.ebp + 0x60u, c.edx);  // 0043AAAF mov [ebp+0x60], edx
    W32(c.ebp + 0x64u, c.eax);  // 0043AAB2 mov [ebp+0x64], eax
    ua = R32(c.esp + 0x30u); ub = 0x8u;
    W32(c.ebp + 0x68u, c.ecx);  // 0043AABA mov [ebp+0x68], ecx
    if (ua <= ub) {  // 0043AABD jnbe 0x0043AAD0
        Push(c, 0xCu);  // 0043AABF push 0x0C
        Push(c, 0x9u);  // 0043AAC1 push 0x09
        c.ecx = c.esp + 0x30u;  // 0043AAC3 lea ecx, [esp+0x30]
        CallAt(c, 0x0045C620, 0x0043AACC);  // 0043AAC7 call 0x0045C620
        c.esi = R32(c.esp + 0x28u);  // 0043AACC mov esi, [esp+0x28]
    }
    LoadSS(c, 0, R32(0x7F6F8Cu));  // 0043AAD0 movss xmm0, dword ptr [0x007F6F8C]
    ua = R32(c.esp + 0x3Cu); ub = 0x9u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043AADD movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6F88u));  // 0043AAE3 movss xmm0, dword ptr [0x007F6F88]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043AAEB movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6F84u));  // 0043AAF1 movss xmm0, dword ptr [0x007F6F84]
    W32(c.esi + 0x20u, 0x6488A13u);  // 0043AAF9 mov dword ptr [esi+0x20], 0x6488A13
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043AB00 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043AB06 jnbe 0x0043AB19
        Push(c, 0xDu);  // 0043AB08 push 0x0D
        Push(c, 0xAu);  // 0043AB0A push 0x0A
        c.ecx = c.esp + 0x3Cu;  // 0043AB0C lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x0043AB15);  // 0043AB10 call 0x0045CDE0
        c.ebp = R32(c.esp + 0x34u);  // 0043AB15 mov ebp, [esp+0x34]
    }
    c.edx = R32(c.esp + 0x40u);  // 0043AB19 mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 0043AB1D mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 0043AB21 mov ecx, [esp+0x48]
    W32(c.ebp + 0x6Cu, c.edx);  // 0043AB25 mov [ebp+0x6C], edx
    W32(c.ebp + 0x70u, c.eax);  // 0043AB28 mov [ebp+0x70], eax
    ua = R32(c.esp + 0x30u); ub = 0x9u;
    W32(c.ebp + 0x74u, c.ecx);  // 0043AB30 mov [ebp+0x74], ecx
    if (ua <= ub) {  // 0043AB33 jnbe 0x0043AB46
        Push(c, 0xDu);  // 0043AB35 push 0x0D
        Push(c, 0xAu);  // 0043AB37 push 0x0A
        c.ecx = c.esp + 0x30u;  // 0043AB39 lea ecx, [esp+0x30]
        CallAt(c, 0x0045C620, 0x0043AB42);  // 0043AB3D call 0x0045C620
        c.esi = R32(c.esp + 0x28u);  // 0043AB42 mov esi, [esp+0x28]
    }
    LoadSS(c, 0, R32(0x7F6F80u));  // 0043AB46 movss xmm0, dword ptr [0x007F6F80]
    ua = R32(c.esp + 0x3Cu); ub = 0xAu;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043AB53 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6F7Cu));  // 0043AB59 movss xmm0, dword ptr [0x007F6F7C]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043AB61 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6F78u));  // 0043AB67 movss xmm0, dword ptr [0x007F6F78]
    W32(c.esi + 0x24u, 0x6488A13u);  // 0043AB6F mov dword ptr [esi+0x24], 0x6488A13
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043AB76 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043AB7C jnbe 0x0043AB8F
        Push(c, 0xEu);  // 0043AB7E push 0x0E
        Push(c, 0xBu);  // 0043AB80 push 0x0B
        c.ecx = c.esp + 0x3Cu;  // 0043AB82 lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x0043AB8B);  // 0043AB86 call 0x0045CDE0
        c.ebp = R32(c.esp + 0x34u);  // 0043AB8B mov ebp, [esp+0x34]
    }
    c.edx = R32(c.esp + 0x40u);  // 0043AB8F mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 0043AB93 mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 0043AB97 mov ecx, [esp+0x48]
    W32(c.ebp + 0x78u, c.edx);  // 0043AB9B mov [ebp+0x78], edx
    W32(c.ebp + 0x7Cu, c.eax);  // 0043AB9E mov [ebp+0x7C], eax
    ua = R32(c.esp + 0x30u); ub = 0xAu;
    W32(c.ebp + 0x80u, c.ecx);  // 0043ABA6 mov [ebp+0x80], ecx
    if (ua <= ub) {  // 0043ABAC jnbe 0x0043ABBF
        Push(c, 0xEu);  // 0043ABAE push 0x0E
        Push(c, 0xBu);  // 0043ABB0 push 0x0B
        c.ecx = c.esp + 0x30u;  // 0043ABB2 lea ecx, [esp+0x30]
        CallAt(c, 0x0045C620, 0x0043ABBB);  // 0043ABB6 call 0x0045C620
        c.esi = R32(c.esp + 0x28u);  // 0043ABBB mov esi, [esp+0x28]
    }
    LoadSS(c, 0, R32(0x7F6F74u));  // 0043ABBF movss xmm0, dword ptr [0x007F6F74]
    ua = R32(c.esp + 0x3Cu); ub = 0xBu;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043ABCC movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6F70u));  // 0043ABD2 movss xmm0, dword ptr [0x007F6F70]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043ABDA movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6F6Cu));  // 0043ABE0 movss xmm0, dword ptr [0x007F6F6C]
    W32(c.esi + 0x28u, 0x6488A13u);  // 0043ABE8 mov dword ptr [esi+0x28], 0x6488A13
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043ABEF movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043ABF5 jnbe 0x0043AC08
        Push(c, 0xFu);  // 0043ABF7 push 0x0F
        Push(c, 0xCu);  // 0043ABF9 push 0x0C
        c.ecx = c.esp + 0x3Cu;  // 0043ABFB lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x0043AC04);  // 0043ABFF call 0x0045CDE0
        c.ebp = R32(c.esp + 0x34u);  // 0043AC04 mov ebp, [esp+0x34]
    }
    c.edx = R32(c.esp + 0x40u);  // 0043AC08 mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 0043AC0C mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 0043AC10 mov ecx, [esp+0x48]
    W32(c.ebp + 0x84u, c.edx);  // 0043AC14 mov [ebp+0x84], edx
    W32(c.ebp + 0x88u, c.eax);  // 0043AC1A mov [ebp+0x88], eax
    ua = R32(c.esp + 0x30u); ub = 0xBu;
    W32(c.ebp + 0x8Cu, c.ecx);  // 0043AC25 mov [ebp+0x8C], ecx
    if (ua <= ub) {  // 0043AC2B jnbe 0x0043AC3E
        Push(c, 0xFu);  // 0043AC2D push 0x0F
        Push(c, 0xCu);  // 0043AC2F push 0x0C
        c.ecx = c.esp + 0x30u;  // 0043AC31 lea ecx, [esp+0x30]
        CallAt(c, 0x0045C620, 0x0043AC3A);  // 0043AC35 call 0x0045C620
        c.esi = R32(c.esp + 0x28u);  // 0043AC3A mov esi, [esp+0x28]
    }
    LoadSS(c, 0, R32(0x7F6F68u));  // 0043AC3E movss xmm0, dword ptr [0x007F6F68]
    ua = R32(c.esp + 0x3Cu); ub = 0xCu;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043AC4B movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6F64u));  // 0043AC51 movss xmm0, dword ptr [0x007F6F64]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043AC59 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6F60u));  // 0043AC5F movss xmm0, dword ptr [0x007F6F60]
    W32(c.esi + 0x2Cu, 0x6488A13u);  // 0043AC67 mov dword ptr [esi+0x2C], 0x6488A13
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043AC6E movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043AC74 jnbe 0x0043AC87
        Push(c, 0x10u);  // 0043AC76 push 0x10
        Push(c, 0xDu);  // 0043AC78 push 0x0D
        c.ecx = c.esp + 0x3Cu;  // 0043AC7A lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x0043AC83);  // 0043AC7E call 0x0045CDE0
        c.ebp = R32(c.esp + 0x34u);  // 0043AC83 mov ebp, [esp+0x34]
    }
    c.edx = R32(c.esp + 0x40u);  // 0043AC87 mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 0043AC8B mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 0043AC8F mov ecx, [esp+0x48]
    W32(c.ebp + 0x90u, c.edx);  // 0043AC93 mov [ebp+0x90], edx
    W32(c.ebp + 0x94u, c.eax);  // 0043AC99 mov [ebp+0x94], eax
    ua = R32(c.esp + 0x30u); ub = 0xCu;
    W32(c.ebp + 0x98u, c.ecx);  // 0043ACA4 mov [ebp+0x98], ecx
    if (ua <= ub) {  // 0043ACAA jnbe 0x0043ACBD
        Push(c, 0x10u);  // 0043ACAC push 0x10
        Push(c, 0xDu);  // 0043ACAE push 0x0D
        c.ecx = c.esp + 0x30u;  // 0043ACB0 lea ecx, [esp+0x30]
        CallAt(c, 0x0045C620, 0x0043ACB9);  // 0043ACB4 call 0x0045C620
        c.esi = R32(c.esp + 0x28u);  // 0043ACB9 mov esi, [esp+0x28]
    }
    LoadSS(c, 0, R32(0x7F6F5Cu));  // 0043ACBD movss xmm0, dword ptr [0x007F6F5C]
    ua = R32(c.esp + 0x3Cu); ub = 0xDu;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043ACCA movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6F58u));  // 0043ACD0 movss xmm0, dword ptr [0x007F6F58]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043ACD8 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6F54u));  // 0043ACDE movss xmm0, dword ptr [0x007F6F54]
    W32(c.esi + 0x30u, 0x6488A13u);  // 0043ACE6 mov dword ptr [esi+0x30], 0x6488A13
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043ACED movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043ACF3 jnbe 0x0043AD06
        Push(c, 0x11u);  // 0043ACF5 push 0x11
        Push(c, 0xEu);  // 0043ACF7 push 0x0E
        c.ecx = c.esp + 0x3Cu;  // 0043ACF9 lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x0043AD02);  // 0043ACFD call 0x0045CDE0
        c.ebp = R32(c.esp + 0x34u);  // 0043AD02 mov ebp, [esp+0x34]
    }
    c.edx = R32(c.esp + 0x40u);  // 0043AD06 mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 0043AD0A mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 0043AD0E mov ecx, [esp+0x48]
    W32(c.ebp + 0x9Cu, c.edx);  // 0043AD12 mov [ebp+0x9C], edx
    W32(c.ebp + 0xA0u, c.eax);  // 0043AD18 mov [ebp+0xA0], eax
    ua = R32(c.esp + 0x30u); ub = 0xDu;
    W32(c.ebp + 0xA4u, c.ecx);  // 0043AD23 mov [ebp+0xA4], ecx
    if (ua <= ub) {  // 0043AD29 jnbe 0x0043AD3C
        Push(c, 0x11u);  // 0043AD2B push 0x11
        Push(c, 0xEu);  // 0043AD2D push 0x0E
        c.ecx = c.esp + 0x30u;  // 0043AD2F lea ecx, [esp+0x30]
        CallAt(c, 0x0045C620, 0x0043AD38);  // 0043AD33 call 0x0045C620
        c.esi = R32(c.esp + 0x28u);  // 0043AD38 mov esi, [esp+0x28]
    }
    LoadSS(c, 0, R32(0x7F6F50u));  // 0043AD3C movss xmm0, dword ptr [0x007F6F50]
    ua = R32(c.esp + 0x3Cu); ub = 0xEu;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043AD49 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6F4Cu));  // 0043AD4F movss xmm0, dword ptr [0x007F6F4C]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043AD57 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6F48u));  // 0043AD5D movss xmm0, dword ptr [0x007F6F48]
    W32(c.esi + 0x34u, 0x6488A13u);  // 0043AD65 mov dword ptr [esi+0x34], 0x6488A13
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043AD6C movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043AD72 jnbe 0x0043AD85
        Push(c, 0x12u);  // 0043AD74 push 0x12
        Push(c, 0xFu);  // 0043AD76 push 0x0F
        c.ecx = c.esp + 0x3Cu;  // 0043AD78 lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x0043AD81);  // 0043AD7C call 0x0045CDE0
        c.ebp = R32(c.esp + 0x34u);  // 0043AD81 mov ebp, [esp+0x34]
    }
    c.edx = R32(c.esp + 0x40u);  // 0043AD85 mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 0043AD89 mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 0043AD8D mov ecx, [esp+0x48]
    W32(c.ebp + 0xA8u, c.edx);  // 0043AD91 mov [ebp+0xA8], edx
    W32(c.ebp + 0xACu, c.eax);  // 0043AD97 mov [ebp+0xAC], eax
    ua = R32(c.esp + 0x30u); ub = 0xEu;
    W32(c.ebp + 0xB0u, c.ecx);  // 0043ADA2 mov [ebp+0xB0], ecx
    if (ua > ub) {  // 0043ADA8 jbe 0x0043ADB8
        c.eax = c.esi + 0x38u;  // 0043ADAA lea eax, [esi+0x38]
        W32(c.eax, 0x6E35C4Cu);  // 0043ADAD mov dword ptr [eax], 0x6E35C4C
        goto loc_0043C2E2;  // 0043ADB3 jmp 0x0043C2E2
    }
    Push(c, 0x12u);  // 0043ADB8 push 0x12
    Push(c, 0xFu);  // 0043ADBA push 0x0F
    c.ecx = c.esp + 0x30u;  // 0043ADBC lea ecx, [esp+0x30]
    CallAt(c, 0x0045C620, 0x0043ADC5);  // 0043ADC0 call 0x0045C620
    c.eax = R32(c.esp + 0x28u);  // 0043ADC5 mov eax, [esp+0x28]
    c.eax = c.eax + 0x38u;  // 0043ADC9 add eax, 0x38
    W32(c.eax, 0x6E35C4Cu);  // 0043ADCC mov dword ptr [eax], 0x6E35C4C
    goto loc_0043C2E2;  // 0043ADD2 jmp 0x0043C2E2
loc_0043ADD7:
    c.edx = c.esp + 0x64u;  // 0043ADD7 lea edx, [esp+0x64]
    Push(c, 0x8351BCu);  // 0043ADDB push 0x8351BC
    Push(c, c.edx);  // 0043ADE0 push edx
    CallAt(c, 0x0011D7C0, 0x0043ADE6);  // 0043ADE1 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0043ADE6 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0043C2E2;  // 0043ADEB jz 0x0043C2E2
    LoadSS(c, 0, R32(0x7F6F44u));  // 0043ADF1 movss xmm0, dword ptr [0x007F6F44]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043ADF9 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6F40u));  // 0043ADFF movss xmm0, dword ptr [0x007F6F40]
    Push(c, 0x4u);  // 0043AE07 push 0x04
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043AE09 movss [esp+0x48], xmm0
    LoadSS(c, 0, R32(0x7F6F3Cu));  // 0043AE0F movss xmm0, dword ptr [0x007F6F3C]
    Push(c, 0x1u);  // 0043AE17 push 0x01
    c.ecx = c.esp + 0x3Cu;  // 0043AE19 lea ecx, [esp+0x3C]
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0043AE1D movss [esp+0x50], xmm0
    CallAt(c, 0x0045CDE0, 0x0043AE28);  // 0043AE23 call 0x0045CDE0
    c.ebp = R32(c.esp + 0x34u);  // 0043AE28 mov ebp, [esp+0x34]
    c.ecx = R32(c.esp + 0x40u);  // 0043AE2C mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 0043AE30 mov edx, [esp+0x44]
    c.eax = c.ebp;  // 0043AE34 mov eax, ebp
    W32(c.eax, c.ecx);  // 0043AE36 mov [eax], ecx
    c.ecx = R32(c.esp + 0x48u);  // 0043AE38 mov ecx, [esp+0x48]
    W32(c.eax + 0x4u, c.edx);  // 0043AE3C mov [eax+0x04], edx
    Push(c, 0x4u);  // 0043AE3F push 0x04
    W32(c.eax + 0x8u, c.ecx);  // 0043AE41 mov [eax+0x08], ecx
    Push(c, 0x1u);  // 0043AE44 push 0x01
    c.ecx = c.esp + 0x30u;  // 0043AE46 lea ecx, [esp+0x30]
    CallAt(c, 0x0045C620, 0x0043AE4F);  // 0043AE4A call 0x0045C620
    LoadSS(c, 0, R32(0x7F6F38u));  // 0043AE4F movss xmm0, dword ptr [0x007F6F38]
    ua = R32(c.esp + 0x3Cu); ub = 0x1u;
    c.esi = R32(c.esp + 0x28u);  // 0043AE5C mov esi, [esp+0x28]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043AE60 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6F34u));  // 0043AE66 movss xmm0, dword ptr [0x007F6F34]
    c.edi = 0x33AA34u;  // 0043AE6E mov edi, 0x33AA34
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043AE73 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6F30u));  // 0043AE79 movss xmm0, dword ptr [0x007F6F30]
    W32(c.esi, c.edi);  // 0043AE81 mov [esi], edi
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043AE83 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043AE89 jnbe 0x0043AE9C
        Push(c, 0x5u);  // 0043AE8B push 0x05
        Push(c, 0x2u);  // 0043AE8D push 0x02
        c.ecx = c.esp + 0x3Cu;  // 0043AE8F lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x0043AE98);  // 0043AE93 call 0x0045CDE0
        c.ebp = R32(c.esp + 0x34u);  // 0043AE98 mov ebp, [esp+0x34]
    }
    c.edx = R32(c.esp + 0x40u);  // 0043AE9C mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 0043AEA0 mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 0043AEA4 mov ecx, [esp+0x48]
    W32(c.ebp + 0xCu, c.edx);  // 0043AEA8 mov [ebp+0x0C], edx
    W32(c.ebp + 0x10u, c.eax);  // 0043AEAB mov [ebp+0x10], eax
    ua = R32(c.esp + 0x30u); ub = 0x1u;
    W32(c.ebp + 0x14u, c.ecx);  // 0043AEB3 mov [ebp+0x14], ecx
    if (ua <= ub) {  // 0043AEB6 jnbe 0x0043AEC9
        Push(c, 0x5u);  // 0043AEB8 push 0x05
        Push(c, 0x2u);  // 0043AEBA push 0x02
        c.ecx = c.esp + 0x30u;  // 0043AEBC lea ecx, [esp+0x30]
        CallAt(c, 0x0045C620, 0x0043AEC5);  // 0043AEC0 call 0x0045C620
        c.esi = R32(c.esp + 0x28u);  // 0043AEC5 mov esi, [esp+0x28]
    }
    LoadSS(c, 0, R32(0x7F6F2Cu));  // 0043AEC9 movss xmm0, dword ptr [0x007F6F2C]
    ua = R32(c.esp + 0x3Cu); ub = 0x2u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043AED6 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6F28u));  // 0043AEDC movss xmm0, dword ptr [0x007F6F28]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043AEE4 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6F24u));  // 0043AEEA movss xmm0, dword ptr [0x007F6F24]
    W32(c.esi + 0x4u, c.edi);  // 0043AEF2 mov [esi+0x04], edi
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043AEF5 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043AEFB jnbe 0x0043AF0E
        Push(c, 0x6u);  // 0043AEFD push 0x06
        Push(c, 0x3u);  // 0043AEFF push 0x03
        c.ecx = c.esp + 0x3Cu;  // 0043AF01 lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x0043AF0A);  // 0043AF05 call 0x0045CDE0
        c.ebp = R32(c.esp + 0x34u);  // 0043AF0A mov ebp, [esp+0x34]
    }
    c.edx = R32(c.esp + 0x40u);  // 0043AF0E mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 0043AF12 mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 0043AF16 mov ecx, [esp+0x48]
    W32(c.ebp + 0x18u, c.edx);  // 0043AF1A mov [ebp+0x18], edx
    W32(c.ebp + 0x1Cu, c.eax);  // 0043AF1D mov [ebp+0x1C], eax
    ua = R32(c.esp + 0x30u); ub = 0x2u;
    W32(c.ebp + 0x20u, c.ecx);  // 0043AF25 mov [ebp+0x20], ecx
    if (ua <= ub) {  // 0043AF28 jnbe 0x0043AF3B
        Push(c, 0x6u);  // 0043AF2A push 0x06
        Push(c, 0x3u);  // 0043AF2C push 0x03
        c.ecx = c.esp + 0x30u;  // 0043AF2E lea ecx, [esp+0x30]
        CallAt(c, 0x0045C620, 0x0043AF37);  // 0043AF32 call 0x0045C620
        c.esi = R32(c.esp + 0x28u);  // 0043AF37 mov esi, [esp+0x28]
    }
    LoadSS(c, 0, R32(0x7F6F20u));  // 0043AF3B movss xmm0, dword ptr [0x007F6F20]
    ua = R32(c.esp + 0x3Cu); ub = 0x3u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043AF48 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6F1Cu));  // 0043AF4E movss xmm0, dword ptr [0x007F6F1C]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043AF56 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6F18u));  // 0043AF5C movss xmm0, dword ptr [0x007F6F18]
    W32(c.esi + 0x8u, c.edi);  // 0043AF64 mov [esi+0x08], edi
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043AF67 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043AF6D jnbe 0x0043AF80
        Push(c, 0x7u);  // 0043AF6F push 0x07
        Push(c, 0x4u);  // 0043AF71 push 0x04
        c.ecx = c.esp + 0x3Cu;  // 0043AF73 lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x0043AF7C);  // 0043AF77 call 0x0045CDE0
        c.ebp = R32(c.esp + 0x34u);  // 0043AF7C mov ebp, [esp+0x34]
    }
    c.edx = R32(c.esp + 0x40u);  // 0043AF80 mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 0043AF84 mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 0043AF88 mov ecx, [esp+0x48]
    W32(c.ebp + 0x24u, c.edx);  // 0043AF8C mov [ebp+0x24], edx
    W32(c.ebp + 0x28u, c.eax);  // 0043AF8F mov [ebp+0x28], eax
    ua = R32(c.esp + 0x30u); ub = 0x3u;
    W32(c.ebp + 0x2Cu, c.ecx);  // 0043AF97 mov [ebp+0x2C], ecx
    if (ua <= ub) {  // 0043AF9A jnbe 0x0043AFAD
        Push(c, 0x7u);  // 0043AF9C push 0x07
        Push(c, 0x4u);  // 0043AF9E push 0x04
        c.ecx = c.esp + 0x30u;  // 0043AFA0 lea ecx, [esp+0x30]
        CallAt(c, 0x0045C620, 0x0043AFA9);  // 0043AFA4 call 0x0045C620
        c.esi = R32(c.esp + 0x28u);  // 0043AFA9 mov esi, [esp+0x28]
    }
    LoadSS(c, 0, R32(0x7F6F14u));  // 0043AFAD movss xmm0, dword ptr [0x007F6F14]
    ua = R32(c.esp + 0x3Cu); ub = 0x4u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043AFBA movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6F10u));  // 0043AFC0 movss xmm0, dword ptr [0x007F6F10]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043AFC8 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6F0Cu));  // 0043AFCE movss xmm0, dword ptr [0x007F6F0C]
    W32(c.esi + 0xCu, c.edi);  // 0043AFD6 mov [esi+0x0C], edi
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043AFD9 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043AFDF jnbe 0x0043AFF2
        Push(c, 0x8u);  // 0043AFE1 push 0x08
        Push(c, 0x5u);  // 0043AFE3 push 0x05
        c.ecx = c.esp + 0x3Cu;  // 0043AFE5 lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x0043AFEE);  // 0043AFE9 call 0x0045CDE0
        c.ebp = R32(c.esp + 0x34u);  // 0043AFEE mov ebp, [esp+0x34]
    }
    c.edx = R32(c.esp + 0x40u);  // 0043AFF2 mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 0043AFF6 mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 0043AFFA mov ecx, [esp+0x48]
    W32(c.ebp + 0x30u, c.edx);  // 0043AFFE mov [ebp+0x30], edx
    W32(c.ebp + 0x34u, c.eax);  // 0043B001 mov [ebp+0x34], eax
    ua = R32(c.esp + 0x30u); ub = 0x4u;
    W32(c.ebp + 0x38u, c.ecx);  // 0043B009 mov [ebp+0x38], ecx
    if (ua <= ub) {  // 0043B00C jnbe 0x0043B01F
        Push(c, 0x8u);  // 0043B00E push 0x08
        Push(c, 0x5u);  // 0043B010 push 0x05
        c.ecx = c.esp + 0x30u;  // 0043B012 lea ecx, [esp+0x30]
        CallAt(c, 0x0045C620, 0x0043B01B);  // 0043B016 call 0x0045C620
        c.esi = R32(c.esp + 0x28u);  // 0043B01B mov esi, [esp+0x28]
    }
    LoadSS(c, 0, R32(0x7F6F08u));  // 0043B01F movss xmm0, dword ptr [0x007F6F08]
    ua = R32(c.esp + 0x3Cu); ub = 0x5u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043B02C movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6F04u));  // 0043B032 movss xmm0, dword ptr [0x007F6F04]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043B03A movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6F00u));  // 0043B040 movss xmm0, dword ptr [0x007F6F00]
    W32(c.esi + 0x10u, 0x6488A13u);  // 0043B048 mov dword ptr [esi+0x10], 0x6488A13
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043B04F movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043B055 jnbe 0x0043B068
        Push(c, 0x9u);  // 0043B057 push 0x09
        Push(c, 0x6u);  // 0043B059 push 0x06
        c.ecx = c.esp + 0x3Cu;  // 0043B05B lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x0043B064);  // 0043B05F call 0x0045CDE0
        c.ebp = R32(c.esp + 0x34u);  // 0043B064 mov ebp, [esp+0x34]
    }
    c.edx = R32(c.esp + 0x40u);  // 0043B068 mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 0043B06C mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 0043B070 mov ecx, [esp+0x48]
    W32(c.ebp + 0x3Cu, c.edx);  // 0043B074 mov [ebp+0x3C], edx
    W32(c.ebp + 0x40u, c.eax);  // 0043B077 mov [ebp+0x40], eax
    ua = R32(c.esp + 0x30u); ub = 0x5u;
    W32(c.ebp + 0x44u, c.ecx);  // 0043B07F mov [ebp+0x44], ecx
    if (ua <= ub) {  // 0043B082 jnbe 0x0043B095
        Push(c, 0x9u);  // 0043B084 push 0x09
        Push(c, 0x6u);  // 0043B086 push 0x06
        c.ecx = c.esp + 0x30u;  // 0043B088 lea ecx, [esp+0x30]
        CallAt(c, 0x0045C620, 0x0043B091);  // 0043B08C call 0x0045C620
        c.esi = R32(c.esp + 0x28u);  // 0043B091 mov esi, [esp+0x28]
    }
    LoadSS(c, 0, R32(0x7F6EFCu));  // 0043B095 movss xmm0, dword ptr [0x007F6EFC]
    ua = R32(c.esp + 0x3Cu); ub = 0x6u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043B0A2 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6EF8u));  // 0043B0A8 movss xmm0, dword ptr [0x007F6EF8]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043B0B0 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6EF4u));  // 0043B0B6 movss xmm0, dword ptr [0x007F6EF4]
    W32(c.esi + 0x14u, 0x6488A13u);  // 0043B0BE mov dword ptr [esi+0x14], 0x6488A13
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043B0C5 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043B0CB jnbe 0x0043B0DE
        Push(c, 0xAu);  // 0043B0CD push 0x0A
        Push(c, 0x7u);  // 0043B0CF push 0x07
        c.ecx = c.esp + 0x3Cu;  // 0043B0D1 lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x0043B0DA);  // 0043B0D5 call 0x0045CDE0
        c.ebp = R32(c.esp + 0x34u);  // 0043B0DA mov ebp, [esp+0x34]
    }
    c.edx = R32(c.esp + 0x40u);  // 0043B0DE mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 0043B0E2 mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 0043B0E6 mov ecx, [esp+0x48]
    W32(c.ebp + 0x48u, c.edx);  // 0043B0EA mov [ebp+0x48], edx
    W32(c.ebp + 0x4Cu, c.eax);  // 0043B0ED mov [ebp+0x4C], eax
    ua = R32(c.esp + 0x30u); ub = 0x6u;
    W32(c.ebp + 0x50u, c.ecx);  // 0043B0F5 mov [ebp+0x50], ecx
    if (ua <= ub) {  // 0043B0F8 jnbe 0x0043B10B
        Push(c, 0xAu);  // 0043B0FA push 0x0A
        Push(c, 0x7u);  // 0043B0FC push 0x07
        c.ecx = c.esp + 0x30u;  // 0043B0FE lea ecx, [esp+0x30]
        CallAt(c, 0x0045C620, 0x0043B107);  // 0043B102 call 0x0045C620
        c.esi = R32(c.esp + 0x28u);  // 0043B107 mov esi, [esp+0x28]
    }
    LoadSS(c, 0, R32(0x7F6EF0u));  // 0043B10B movss xmm0, dword ptr [0x007F6EF0]
    ua = R32(c.esp + 0x3Cu); ub = 0x7u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043B118 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6EECu));  // 0043B11E movss xmm0, dword ptr [0x007F6EEC]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043B126 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6EE8u));  // 0043B12C movss xmm0, dword ptr [0x007F6EE8]
    W32(c.esi + 0x18u, 0x6488A13u);  // 0043B134 mov dword ptr [esi+0x18], 0x6488A13
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043B13B movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043B141 jnbe 0x0043B154
        Push(c, 0xBu);  // 0043B143 push 0x0B
        Push(c, 0x8u);  // 0043B145 push 0x08
        c.ecx = c.esp + 0x3Cu;  // 0043B147 lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x0043B150);  // 0043B14B call 0x0045CDE0
        c.ebp = R32(c.esp + 0x34u);  // 0043B150 mov ebp, [esp+0x34]
    }
    c.edx = R32(c.esp + 0x40u);  // 0043B154 mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 0043B158 mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 0043B15C mov ecx, [esp+0x48]
    W32(c.ebp + 0x54u, c.edx);  // 0043B160 mov [ebp+0x54], edx
    W32(c.ebp + 0x58u, c.eax);  // 0043B163 mov [ebp+0x58], eax
    ua = R32(c.esp + 0x30u); ub = 0x7u;
    W32(c.ebp + 0x5Cu, c.ecx);  // 0043B16B mov [ebp+0x5C], ecx
    if (ua <= ub) {  // 0043B16E jnbe 0x0043B181
        Push(c, 0xBu);  // 0043B170 push 0x0B
        Push(c, 0x8u);  // 0043B172 push 0x08
        c.ecx = c.esp + 0x30u;  // 0043B174 lea ecx, [esp+0x30]
        CallAt(c, 0x0045C620, 0x0043B17D);  // 0043B178 call 0x0045C620
        c.esi = R32(c.esp + 0x28u);  // 0043B17D mov esi, [esp+0x28]
    }
    LoadSS(c, 0, R32(0x7F6EE4u));  // 0043B181 movss xmm0, dword ptr [0x007F6EE4]
    ua = R32(c.esp + 0x3Cu); ub = 0x8u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043B18E movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6EE0u));  // 0043B194 movss xmm0, dword ptr [0x007F6EE0]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043B19C movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6EDCu));  // 0043B1A2 movss xmm0, dword ptr [0x007F6EDC]
    W32(c.esi + 0x1Cu, 0x38B00Bu);  // 0043B1AA mov dword ptr [esi+0x1C], 0x38B00B
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043B1B1 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043B1B7 jnbe 0x0043B1CA
        Push(c, 0xCu);  // 0043B1B9 push 0x0C
        Push(c, 0x9u);  // 0043B1BB push 0x09
        c.ecx = c.esp + 0x3Cu;  // 0043B1BD lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x0043B1C6);  // 0043B1C1 call 0x0045CDE0
        c.ebp = R32(c.esp + 0x34u);  // 0043B1C6 mov ebp, [esp+0x34]
    }
    c.edx = R32(c.esp + 0x40u);  // 0043B1CA mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 0043B1CE mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 0043B1D2 mov ecx, [esp+0x48]
    W32(c.ebp + 0x60u, c.edx);  // 0043B1D6 mov [ebp+0x60], edx
    W32(c.ebp + 0x64u, c.eax);  // 0043B1D9 mov [ebp+0x64], eax
    ua = R32(c.esp + 0x30u); ub = 0x8u;
    W32(c.ebp + 0x68u, c.ecx);  // 0043B1E1 mov [ebp+0x68], ecx
    if (ua <= ub) {  // 0043B1E4 jnbe 0x0043B1F7
        Push(c, 0xCu);  // 0043B1E6 push 0x0C
        Push(c, 0x9u);  // 0043B1E8 push 0x09
        c.ecx = c.esp + 0x30u;  // 0043B1EA lea ecx, [esp+0x30]
        CallAt(c, 0x0045C620, 0x0043B1F3);  // 0043B1EE call 0x0045C620
        c.esi = R32(c.esp + 0x28u);  // 0043B1F3 mov esi, [esp+0x28]
    }
    LoadSS(c, 0, R32(0x7F6ED8u));  // 0043B1F7 movss xmm0, dword ptr [0x007F6ED8]
    ua = R32(c.esp + 0x3Cu); ub = 0x9u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043B204 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6ED4u));  // 0043B20A movss xmm0, dword ptr [0x007F6ED4]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043B212 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6ED0u));  // 0043B218 movss xmm0, dword ptr [0x007F6ED0]
    W32(c.esi + 0x20u, c.edi);  // 0043B220 mov [esi+0x20], edi
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043B223 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043B229 jnbe 0x0043B23C
        Push(c, 0xDu);  // 0043B22B push 0x0D
        Push(c, 0xAu);  // 0043B22D push 0x0A
        c.ecx = c.esp + 0x3Cu;  // 0043B22F lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x0043B238);  // 0043B233 call 0x0045CDE0
        c.ebp = R32(c.esp + 0x34u);  // 0043B238 mov ebp, [esp+0x34]
    }
    c.edx = R32(c.esp + 0x40u);  // 0043B23C mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 0043B240 mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 0043B244 mov ecx, [esp+0x48]
    W32(c.ebp + 0x6Cu, c.edx);  // 0043B248 mov [ebp+0x6C], edx
    W32(c.ebp + 0x70u, c.eax);  // 0043B24B mov [ebp+0x70], eax
    ua = R32(c.esp + 0x30u); ub = 0x9u;
    W32(c.ebp + 0x74u, c.ecx);  // 0043B253 mov [ebp+0x74], ecx
    if (ua <= ub) {  // 0043B256 jnbe 0x0043B269
        Push(c, 0xDu);  // 0043B258 push 0x0D
        Push(c, 0xAu);  // 0043B25A push 0x0A
        c.ecx = c.esp + 0x30u;  // 0043B25C lea ecx, [esp+0x30]
        CallAt(c, 0x0045C620, 0x0043B265);  // 0043B260 call 0x0045C620
        c.esi = R32(c.esp + 0x28u);  // 0043B265 mov esi, [esp+0x28]
    }
    LoadSS(c, 0, R32(0x7F6ECCu));  // 0043B269 movss xmm0, dword ptr [0x007F6ECC]
    ua = R32(c.esp + 0x3Cu); ub = 0xAu;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043B276 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6EC8u));  // 0043B27C movss xmm0, dword ptr [0x007F6EC8]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043B284 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6EC4u));  // 0043B28A movss xmm0, dword ptr [0x007F6EC4]
    W32(c.esi + 0x24u, c.edi);  // 0043B292 mov [esi+0x24], edi
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043B295 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043B29B jnbe 0x0043B2AE
        Push(c, 0xEu);  // 0043B29D push 0x0E
        Push(c, 0xBu);  // 0043B29F push 0x0B
        c.ecx = c.esp + 0x3Cu;  // 0043B2A1 lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x0043B2AA);  // 0043B2A5 call 0x0045CDE0
        c.ebp = R32(c.esp + 0x34u);  // 0043B2AA mov ebp, [esp+0x34]
    }
    c.edx = R32(c.esp + 0x40u);  // 0043B2AE mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 0043B2B2 mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 0043B2B6 mov ecx, [esp+0x48]
    W32(c.ebp + 0x78u, c.edx);  // 0043B2BA mov [ebp+0x78], edx
    W32(c.ebp + 0x7Cu, c.eax);  // 0043B2BD mov [ebp+0x7C], eax
    ua = R32(c.esp + 0x30u); ub = 0xAu;
    W32(c.ebp + 0x80u, c.ecx);  // 0043B2C5 mov [ebp+0x80], ecx
    if (ua <= ub) {  // 0043B2CB jnbe 0x0043B2DE
        Push(c, 0xEu);  // 0043B2CD push 0x0E
        Push(c, 0xBu);  // 0043B2CF push 0x0B
        c.ecx = c.esp + 0x30u;  // 0043B2D1 lea ecx, [esp+0x30]
        CallAt(c, 0x0045C620, 0x0043B2DA);  // 0043B2D5 call 0x0045C620
        c.esi = R32(c.esp + 0x28u);  // 0043B2DA mov esi, [esp+0x28]
    }
    LoadSS(c, 0, R32(0x7F6EC0u));  // 0043B2DE movss xmm0, dword ptr [0x007F6EC0]
    ua = R32(c.esp + 0x3Cu); ub = 0xBu;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043B2EB movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6EBCu));  // 0043B2F1 movss xmm0, dword ptr [0x007F6EBC]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043B2F9 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6EB8u));  // 0043B2FF movss xmm0, dword ptr [0x007F6EB8]
    W32(c.esi + 0x28u, 0x6488A13u);  // 0043B307 mov dword ptr [esi+0x28], 0x6488A13
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043B30E movss [esp+0x48], xmm0
    c.edi = 0xFu;  // 0043B314 mov edi, 0x0F
    if (ua <= ub) {  // 0043B319 jnbe 0x0043B32B
        Push(c, c.edi);  // 0043B31B push edi
        Push(c, 0xCu);  // 0043B31C push 0x0C
        c.ecx = c.esp + 0x3Cu;  // 0043B31E lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x0043B327);  // 0043B322 call 0x0045CDE0
        c.ebp = R32(c.esp + 0x34u);  // 0043B327 mov ebp, [esp+0x34]
    }
    c.edx = R32(c.esp + 0x40u);  // 0043B32B mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 0043B32F mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 0043B333 mov ecx, [esp+0x48]
    W32(c.ebp + 0x84u, c.edx);  // 0043B337 mov [ebp+0x84], edx
    W32(c.ebp + 0x88u, c.eax);  // 0043B33D mov [ebp+0x88], eax
    ua = R32(c.esp + 0x30u); ub = 0xBu;
    W32(c.ebp + 0x8Cu, c.ecx);  // 0043B348 mov [ebp+0x8C], ecx
    if (ua <= ub) {  // 0043B34E jnbe 0x0043B360
        Push(c, c.edi);  // 0043B350 push edi
        Push(c, 0xCu);  // 0043B351 push 0x0C
        c.ecx = c.esp + 0x30u;  // 0043B353 lea ecx, [esp+0x30]
        CallAt(c, 0x0045C620, 0x0043B35C);  // 0043B357 call 0x0045C620
        c.esi = R32(c.esp + 0x28u);  // 0043B35C mov esi, [esp+0x28]
    }
    LoadSS(c, 0, R32(0x7F6EB4u));  // 0043B360 movss xmm0, dword ptr [0x007F6EB4]
    ua = R32(c.esp + 0x3Cu); ub = 0xCu;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043B36D movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6EB0u));  // 0043B373 movss xmm0, dword ptr [0x007F6EB0]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043B37B movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6EACu));  // 0043B381 movss xmm0, dword ptr [0x007F6EAC]
    W32(c.esi + 0x2Cu, 0x6488A13u);  // 0043B389 mov dword ptr [esi+0x2C], 0x6488A13
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043B390 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043B396 jnbe 0x0043B3A9
        Push(c, 0x10u);  // 0043B398 push 0x10
        Push(c, 0xDu);  // 0043B39A push 0x0D
        c.ecx = c.esp + 0x3Cu;  // 0043B39C lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x0043B3A5);  // 0043B3A0 call 0x0045CDE0
        c.ebp = R32(c.esp + 0x34u);  // 0043B3A5 mov ebp, [esp+0x34]
    }
    c.edx = R32(c.esp + 0x40u);  // 0043B3A9 mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 0043B3AD mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 0043B3B1 mov ecx, [esp+0x48]
    W32(c.ebp + 0x90u, c.edx);  // 0043B3B5 mov [ebp+0x90], edx
    W32(c.ebp + 0x94u, c.eax);  // 0043B3BB mov [ebp+0x94], eax
    ua = R32(c.esp + 0x30u); ub = 0xCu;
    W32(c.ebp + 0x98u, c.ecx);  // 0043B3C6 mov [ebp+0x98], ecx
    if (ua <= ub) {  // 0043B3CC jnbe 0x0043B3DF
        Push(c, 0x10u);  // 0043B3CE push 0x10
        Push(c, 0xDu);  // 0043B3D0 push 0x0D
        c.ecx = c.esp + 0x30u;  // 0043B3D2 lea ecx, [esp+0x30]
        CallAt(c, 0x0045C620, 0x0043B3DB);  // 0043B3D6 call 0x0045C620
        c.esi = R32(c.esp + 0x28u);  // 0043B3DB mov esi, [esp+0x28]
    }
    LoadSS(c, 0, R32(0x7F6EA8u));  // 0043B3DF movss xmm0, dword ptr [0x007F6EA8]
    ua = R32(c.esp + 0x3Cu); ub = 0xDu;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043B3EC movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6EA4u));  // 0043B3F2 movss xmm0, dword ptr [0x007F6EA4]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043B3FA movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6EA0u));  // 0043B400 movss xmm0, dword ptr [0x007F6EA0]
    W32(c.esi + 0x30u, 0x6488A13u);  // 0043B408 mov dword ptr [esi+0x30], 0x6488A13
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043B40F movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043B415 jnbe 0x0043B428
        Push(c, 0x11u);  // 0043B417 push 0x11
        Push(c, 0xEu);  // 0043B419 push 0x0E
        c.ecx = c.esp + 0x3Cu;  // 0043B41B lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x0043B424);  // 0043B41F call 0x0045CDE0
        c.ebp = R32(c.esp + 0x34u);  // 0043B424 mov ebp, [esp+0x34]
    }
    c.edx = R32(c.esp + 0x40u);  // 0043B428 mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 0043B42C mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 0043B430 mov ecx, [esp+0x48]
    W32(c.ebp + 0x9Cu, c.edx);  // 0043B434 mov [ebp+0x9C], edx
    W32(c.ebp + 0xA0u, c.eax);  // 0043B43A mov [ebp+0xA0], eax
    ua = R32(c.esp + 0x30u); ub = 0xDu;
    W32(c.ebp + 0xA4u, c.ecx);  // 0043B445 mov [ebp+0xA4], ecx
    if (ua <= ub) {  // 0043B44B jnbe 0x0043B45E
        Push(c, 0x11u);  // 0043B44D push 0x11
        Push(c, 0xEu);  // 0043B44F push 0x0E
        c.ecx = c.esp + 0x30u;  // 0043B451 lea ecx, [esp+0x30]
        CallAt(c, 0x0045C620, 0x0043B45A);  // 0043B455 call 0x0045C620
        c.esi = R32(c.esp + 0x28u);  // 0043B45A mov esi, [esp+0x28]
    }
    LoadSS(c, 0, R32(0x7F6E9Cu));  // 0043B45E movss xmm0, dword ptr [0x007F6E9C]
    ua = R32(c.esp + 0x3Cu); ub = 0xEu;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043B46B movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6E98u));  // 0043B471 movss xmm0, dword ptr [0x007F6E98]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043B479 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6E94u));  // 0043B47F movss xmm0, dword ptr [0x007F6E94]
    W32(c.esi + 0x34u, 0x6488A13u);  // 0043B487 mov dword ptr [esi+0x34], 0x6488A13
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043B48E movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043B494 jnbe 0x0043B4A6
        Push(c, 0x12u);  // 0043B496 push 0x12
        Push(c, c.edi);  // 0043B498 push edi
        c.ecx = c.esp + 0x3Cu;  // 0043B499 lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x0043B4A2);  // 0043B49D call 0x0045CDE0
        c.ebp = R32(c.esp + 0x34u);  // 0043B4A2 mov ebp, [esp+0x34]
    }
    c.edx = R32(c.esp + 0x40u);  // 0043B4A6 mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 0043B4AA mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 0043B4AE mov ecx, [esp+0x48]
    W32(c.ebp + 0xA8u, c.edx);  // 0043B4B2 mov [ebp+0xA8], edx
    W32(c.ebp + 0xACu, c.eax);  // 0043B4B8 mov [ebp+0xAC], eax
    ua = R32(c.esp + 0x30u); ub = 0xEu;
    W32(c.ebp + 0xB0u, c.ecx);  // 0043B4C3 mov [ebp+0xB0], ecx
    if (ua <= ub) {  // 0043B4C9 jnbe 0x0043B4DB
        Push(c, 0x12u);  // 0043B4CB push 0x12
        Push(c, c.edi);  // 0043B4CD push edi
        c.ecx = c.esp + 0x30u;  // 0043B4CE lea ecx, [esp+0x30]
        CallAt(c, 0x0045C620, 0x0043B4D7);  // 0043B4D2 call 0x0045C620
        c.esi = R32(c.esp + 0x28u);  // 0043B4D7 mov esi, [esp+0x28]
    }
    LoadSS(c, 0, R32(0x7F6E90u));  // 0043B4DB movss xmm0, dword ptr [0x007F6E90]
    ua = R32(c.esp + 0x3Cu); ub = c.edi;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043B4E7 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6E8Cu));  // 0043B4ED movss xmm0, dword ptr [0x007F6E8C]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043B4F5 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6E88u));  // 0043B4FB movss xmm0, dword ptr [0x007F6E88]
    W32(c.esi + 0x38u, 0x6488A13u);  // 0043B503 mov dword ptr [esi+0x38], 0x6488A13
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043B50A movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043B510 jnbe 0x0043B523
        Push(c, 0x13u);  // 0043B512 push 0x13
        Push(c, 0x10u);  // 0043B514 push 0x10
        c.ecx = c.esp + 0x3Cu;  // 0043B516 lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x0043B51F);  // 0043B51A call 0x0045CDE0
        c.ebp = R32(c.esp + 0x34u);  // 0043B51F mov ebp, [esp+0x34]
    }
    c.edx = R32(c.esp + 0x40u);  // 0043B523 mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 0043B527 mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 0043B52B mov ecx, [esp+0x48]
    W32(c.ebp + 0xB4u, c.edx);  // 0043B52F mov [ebp+0xB4], edx
    W32(c.ebp + 0xB8u, c.eax);  // 0043B535 mov [ebp+0xB8], eax
    ua = R32(c.esp + 0x30u); ub = c.edi;
    W32(c.ebp + 0xBCu, c.ecx);  // 0043B53F mov [ebp+0xBC], ecx
    if (ua <= ub) {  // 0043B545 jnbe 0x0043B558
        Push(c, 0x13u);  // 0043B547 push 0x13
        Push(c, 0x10u);  // 0043B549 push 0x10
        c.ecx = c.esp + 0x30u;  // 0043B54B lea ecx, [esp+0x30]
        CallAt(c, 0x0045C620, 0x0043B554);  // 0043B54F call 0x0045C620
        c.esi = R32(c.esp + 0x28u);  // 0043B554 mov esi, [esp+0x28]
    }
    LoadSS(c, 0, R32(0x7F6E84u));  // 0043B558 movss xmm0, dword ptr [0x007F6E84]
    ua = R32(c.esp + 0x3Cu); ub = 0x10u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043B565 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6E80u));  // 0043B56B movss xmm0, dword ptr [0x007F6E80]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043B573 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6E7Cu));  // 0043B579 movss xmm0, dword ptr [0x007F6E7C]
    W32(c.esi + 0x3Cu, 0x6488A13u);  // 0043B581 mov dword ptr [esi+0x3C], 0x6488A13
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043B588 movss [esp+0x48], xmm0
    c.edi = 0x14u;  // 0043B58E mov edi, 0x14
    if (ua <= ub) {  // 0043B593 jnbe 0x0043B5A5
        Push(c, c.edi);  // 0043B595 push edi
        Push(c, 0x11u);  // 0043B596 push 0x11
        c.ecx = c.esp + 0x3Cu;  // 0043B598 lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x0043B5A1);  // 0043B59C call 0x0045CDE0
        c.ebp = R32(c.esp + 0x34u);  // 0043B5A1 mov ebp, [esp+0x34]
    }
    c.edx = R32(c.esp + 0x40u);  // 0043B5A5 mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 0043B5A9 mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 0043B5AD mov ecx, [esp+0x48]
    W32(c.ebp + 0xC0u, c.edx);  // 0043B5B1 mov [ebp+0xC0], edx
    W32(c.ebp + 0xC4u, c.eax);  // 0043B5B7 mov [ebp+0xC4], eax
    ua = R32(c.esp + 0x30u); ub = 0x10u;
    W32(c.ebp + 0xC8u, c.ecx);  // 0043B5C2 mov [ebp+0xC8], ecx
    if (ua <= ub) {  // 0043B5C8 jnbe 0x0043B5DA
        Push(c, c.edi);  // 0043B5CA push edi
        Push(c, 0x11u);  // 0043B5CB push 0x11
        c.ecx = c.esp + 0x30u;  // 0043B5CD lea ecx, [esp+0x30]
        CallAt(c, 0x0045C620, 0x0043B5D6);  // 0043B5D1 call 0x0045C620
        c.esi = R32(c.esp + 0x28u);  // 0043B5D6 mov esi, [esp+0x28]
    }
    LoadSS(c, 0, R32(0x7F6E78u));  // 0043B5DA movss xmm0, dword ptr [0x007F6E78]
    ua = R32(c.esp + 0x3Cu); ub = 0x11u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043B5E7 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6E74u));  // 0043B5ED movss xmm0, dword ptr [0x007F6E74]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043B5F5 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6E70u));  // 0043B5FB movss xmm0, dword ptr [0x007F6E70]
    W32(c.esi + 0x40u, 0x6488A13u);  // 0043B603 mov dword ptr [esi+0x40], 0x6488A13
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043B60A movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043B610 jnbe 0x0043B623
        Push(c, 0x15u);  // 0043B612 push 0x15
        Push(c, 0x12u);  // 0043B614 push 0x12
        c.ecx = c.esp + 0x3Cu;  // 0043B616 lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x0043B61F);  // 0043B61A call 0x0045CDE0
        c.ebp = R32(c.esp + 0x34u);  // 0043B61F mov ebp, [esp+0x34]
    }
    c.edx = R32(c.esp + 0x40u);  // 0043B623 mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 0043B627 mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 0043B62B mov ecx, [esp+0x48]
    W32(c.ebp + 0xCCu, c.edx);  // 0043B62F mov [ebp+0xCC], edx
    W32(c.ebp + 0xD0u, c.eax);  // 0043B635 mov [ebp+0xD0], eax
    ua = R32(c.esp + 0x30u); ub = 0x11u;
    W32(c.ebp + 0xD4u, c.ecx);  // 0043B640 mov [ebp+0xD4], ecx
    if (ua <= ub) {  // 0043B646 jnbe 0x0043B659
        Push(c, 0x15u);  // 0043B648 push 0x15
        Push(c, 0x12u);  // 0043B64A push 0x12
        c.ecx = c.esp + 0x30u;  // 0043B64C lea ecx, [esp+0x30]
        CallAt(c, 0x0045C620, 0x0043B655);  // 0043B650 call 0x0045C620
        c.esi = R32(c.esp + 0x28u);  // 0043B655 mov esi, [esp+0x28]
    }
    LoadSS(c, 0, R32(0x7F6E6Cu));  // 0043B659 movss xmm0, dword ptr [0x007F6E6C]
    ua = R32(c.esp + 0x3Cu); ub = 0x12u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043B666 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6E68u));  // 0043B66C movss xmm0, dword ptr [0x007F6E68]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043B674 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6E64u));  // 0043B67A movss xmm0, dword ptr [0x007F6E64]
    W32(c.esi + 0x44u, 0x6488A13u);  // 0043B682 mov dword ptr [esi+0x44], 0x6488A13
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043B689 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043B68F jnbe 0x0043B6A2
        Push(c, 0x16u);  // 0043B691 push 0x16
        Push(c, 0x13u);  // 0043B693 push 0x13
        c.ecx = c.esp + 0x3Cu;  // 0043B695 lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x0043B69E);  // 0043B699 call 0x0045CDE0
        c.ebp = R32(c.esp + 0x34u);  // 0043B69E mov ebp, [esp+0x34]
    }
    c.edx = R32(c.esp + 0x40u);  // 0043B6A2 mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 0043B6A6 mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 0043B6AA mov ecx, [esp+0x48]
    W32(c.ebp + 0xD8u, c.edx);  // 0043B6AE mov [ebp+0xD8], edx
    W32(c.ebp + 0xDCu, c.eax);  // 0043B6B4 mov [ebp+0xDC], eax
    ua = R32(c.esp + 0x30u); ub = 0x12u;
    W32(c.ebp + 0xE0u, c.ecx);  // 0043B6BF mov [ebp+0xE0], ecx
    if (ua <= ub) {  // 0043B6C5 jnbe 0x0043B6D8
        Push(c, 0x16u);  // 0043B6C7 push 0x16
        Push(c, 0x13u);  // 0043B6C9 push 0x13
        c.ecx = c.esp + 0x30u;  // 0043B6CB lea ecx, [esp+0x30]
        CallAt(c, 0x0045C620, 0x0043B6D4);  // 0043B6CF call 0x0045C620
        c.esi = R32(c.esp + 0x28u);  // 0043B6D4 mov esi, [esp+0x28]
    }
    LoadSS(c, 0, R32(0x7F6E60u));  // 0043B6D8 movss xmm0, dword ptr [0x007F6E60]
    ua = R32(c.esp + 0x3Cu); ub = 0x13u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043B6E5 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6E5Cu));  // 0043B6EB movss xmm0, dword ptr [0x007F6E5C]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043B6F3 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6E58u));  // 0043B6F9 movss xmm0, dword ptr [0x007F6E58]
    W32(c.esi + 0x48u, 0x6488A13u);  // 0043B701 mov dword ptr [esi+0x48], 0x6488A13
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043B708 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043B70E jnbe 0x0043B720
        Push(c, 0x17u);  // 0043B710 push 0x17
        Push(c, c.edi);  // 0043B712 push edi
        c.ecx = c.esp + 0x3Cu;  // 0043B713 lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x0043B71C);  // 0043B717 call 0x0045CDE0
        c.ebp = R32(c.esp + 0x34u);  // 0043B71C mov ebp, [esp+0x34]
    }
    c.edx = R32(c.esp + 0x40u);  // 0043B720 mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 0043B724 mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 0043B728 mov ecx, [esp+0x48]
    W32(c.ebp + 0xE4u, c.edx);  // 0043B72C mov [ebp+0xE4], edx
    W32(c.ebp + 0xE8u, c.eax);  // 0043B732 mov [ebp+0xE8], eax
    ua = R32(c.esp + 0x30u); ub = 0x13u;
    W32(c.ebp + 0xECu, c.ecx);  // 0043B73D mov [ebp+0xEC], ecx
    if (ua <= ub) {  // 0043B743 jnbe 0x0043B755
        Push(c, 0x17u);  // 0043B745 push 0x17
        Push(c, c.edi);  // 0043B747 push edi
        c.ecx = c.esp + 0x30u;  // 0043B748 lea ecx, [esp+0x30]
        CallAt(c, 0x0045C620, 0x0043B751);  // 0043B74C call 0x0045C620
        c.esi = R32(c.esp + 0x28u);  // 0043B751 mov esi, [esp+0x28]
    }
    LoadSS(c, 0, R32(0x7F6E54u));  // 0043B755 movss xmm0, dword ptr [0x007F6E54]
    ua = R32(c.esp + 0x3Cu); ub = c.edi;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043B761 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6E50u));  // 0043B767 movss xmm0, dword ptr [0x007F6E50]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043B76F movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6E4Cu));  // 0043B775 movss xmm0, dword ptr [0x007F6E4C]
    W32(c.esi + 0x4Cu, 0x6488A13u);  // 0043B77D mov dword ptr [esi+0x4C], 0x6488A13
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043B784 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043B78A jnbe 0x0043B79D
        Push(c, 0x18u);  // 0043B78C push 0x18
        Push(c, 0x15u);  // 0043B78E push 0x15
        c.ecx = c.esp + 0x3Cu;  // 0043B790 lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x0043B799);  // 0043B794 call 0x0045CDE0
        c.ebp = R32(c.esp + 0x34u);  // 0043B799 mov ebp, [esp+0x34]
    }
    c.edx = R32(c.esp + 0x40u);  // 0043B79D mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 0043B7A1 mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 0043B7A5 mov ecx, [esp+0x48]
    W32(c.ebp + 0xF0u, c.edx);  // 0043B7A9 mov [ebp+0xF0], edx
    W32(c.ebp + 0xF4u, c.eax);  // 0043B7AF mov [ebp+0xF4], eax
    ua = R32(c.esp + 0x30u); ub = c.edi;
    W32(c.ebp + 0xF8u, c.ecx);  // 0043B7B9 mov [ebp+0xF8], ecx
    if (ua > ub) {  // 0043B7BF jbe 0x0043B7C6
        c.eax = c.esi + 0x50u;  // 0043B7C1 lea eax, [esi+0x50]
        goto loc_0043B7DA;  // 0043B7C4 jmp 0x0043B7DA
    }
    Push(c, 0x18u);  // 0043B7C6 push 0x18
    Push(c, 0x15u);  // 0043B7C8 push 0x15
    c.ecx = c.esp + 0x30u;  // 0043B7CA lea ecx, [esp+0x30]
    CallAt(c, 0x0045C620, 0x0043B7D3);  // 0043B7CE call 0x0045C620
    c.eax = R32(c.esp + 0x28u);  // 0043B7D3 mov eax, [esp+0x28]
    c.eax = c.eax + 0x50u;  // 0043B7D7 add eax, 0x50
loc_0043B7DA:
    LoadSS(c, 0, R32(0x7F6E48u));  // 0043B7DA movss xmm0, dword ptr [0x007F6E48]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043B7E2 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6E44u));  // 0043B7E8 movss xmm0, dword ptr [0x007F6E44]
    Push(c, 0x4u);  // 0043B7F0 push 0x04
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043B7F2 movss [esp+0x48], xmm0
    LoadSS(c, 0, R32(0x7F6E40u));  // 0043B7F8 movss xmm0, dword ptr [0x007F6E40]
    Push(c, 0x1u);  // 0043B800 push 0x01
    c.ecx = c.esp + 0x24u;  // 0043B802 lea ecx, [esp+0x24]
    W32(c.eax, 0x6488A13u);  // 0043B806 mov dword ptr [eax], 0x6488A13
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0043B80C movss [esp+0x50], xmm0
    CallAt(c, 0x0045CDE0, 0x0043B817);  // 0043B812 call 0x0045CDE0
    c.edi = R32(c.esp + 0x1Cu);  // 0043B817 mov edi, [esp+0x1C]
    c.eax = R32(c.esp + 0x40u);  // 0043B81B mov eax, [esp+0x40]
    c.ecx = R32(c.esp + 0x44u);  // 0043B81F mov ecx, [esp+0x44]
    c.edx = c.edi;  // 0043B823 mov edx, edi
    W32(c.edx, c.eax);  // 0043B825 mov [edx], eax
    c.eax = R32(c.esp + 0x48u);  // 0043B827 mov eax, [esp+0x48]
    W32(c.edx + 0x4u, c.ecx);  // 0043B82B mov [edx+0x04], ecx
    Push(c, 0x4u);  // 0043B82E push 0x04
    Push(c, 0x1u);  // 0043B830 push 0x01
    c.ecx = c.esp + 0x18u;  // 0043B832 lea ecx, [esp+0x18]
    W32(c.edx + 0x8u, c.eax);  // 0043B836 mov [edx+0x08], eax
    CallAt(c, 0x0045C620, 0x0043B83E);  // 0043B839 call 0x0045C620
    LoadSS(c, 0, R32(0x7F6E3Cu));  // 0043B83E movss xmm0, dword ptr [0x007F6E3C]
    ua = R32(c.esp + 0x24u); ub = 0x1u;
    c.esi = R32(c.esp + 0x10u);  // 0043B84B mov esi, [esp+0x10]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043B84F movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6E38u));  // 0043B855 movss xmm0, dword ptr [0x007F6E38]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043B85D movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6E34u));  // 0043B863 movss xmm0, dword ptr [0x007F6E34]
    W32(c.esi, 0x33AA34u);  // 0043B86B mov dword ptr [esi], 0x33AA34
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043B871 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043B877 jnbe 0x0043B88A
        Push(c, 0x5u);  // 0043B879 push 0x05
        Push(c, 0x2u);  // 0043B87B push 0x02
        c.ecx = c.esp + 0x24u;  // 0043B87D lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x0043B886);  // 0043B881 call 0x0045CDE0
        c.edi = R32(c.esp + 0x1Cu);  // 0043B886 mov edi, [esp+0x1C]
    }
    c.ecx = R32(c.esp + 0x40u);  // 0043B88A mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 0043B88E mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 0043B892 mov eax, [esp+0x48]
    W32(c.edi + 0xCu, c.ecx);  // 0043B896 mov [edi+0x0C], ecx
    W32(c.edi + 0x10u, c.edx);  // 0043B899 mov [edi+0x10], edx
    W32(c.edi + 0x14u, c.eax);  // 0043B89C mov [edi+0x14], eax
    if (R32(c.esp + 0x18u) <= 0x1u) {  // 0043B8A4 jnbe 0x0043B8B7
        Push(c, 0x5u);  // 0043B8A6 push 0x05
        Push(c, 0x2u);  // 0043B8A8 push 0x02
        c.ecx = c.esp + 0x18u;  // 0043B8AA lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x0043B8B3);  // 0043B8AE call 0x0045C620
        c.esi = R32(c.esp + 0x10u);  // 0043B8B3 mov esi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F6E30u));  // 0043B8B7 movss xmm0, dword ptr [0x007F6E30]
    ua = R32(c.esp + 0x24u); ub = 0x2u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043B8C4 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6E2Cu));  // 0043B8CA movss xmm0, dword ptr [0x007F6E2C]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043B8D2 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6E28u));  // 0043B8D8 movss xmm0, dword ptr [0x007F6E28]
    W32(c.esi + 0x4u, 0x33AA34u);  // 0043B8E0 mov dword ptr [esi+0x04], 0x33AA34
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043B8E7 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043B8ED jnbe 0x0043B900
        Push(c, 0x6u);  // 0043B8EF push 0x06
        Push(c, 0x3u);  // 0043B8F1 push 0x03
        c.ecx = c.esp + 0x24u;  // 0043B8F3 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x0043B8FC);  // 0043B8F7 call 0x0045CDE0
        c.edi = R32(c.esp + 0x1Cu);  // 0043B8FC mov edi, [esp+0x1C]
    }
    c.ecx = R32(c.esp + 0x40u);  // 0043B900 mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 0043B904 mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 0043B908 mov eax, [esp+0x48]
    W32(c.edi + 0x18u, c.ecx);  // 0043B90C mov [edi+0x18], ecx
    W32(c.edi + 0x1Cu, c.edx);  // 0043B90F mov [edi+0x1C], edx
    W32(c.edi + 0x20u, c.eax);  // 0043B912 mov [edi+0x20], eax
    if (R32(c.esp + 0x18u) <= 0x2u) {  // 0043B91A jnbe 0x0043B92D
        Push(c, 0x6u);  // 0043B91C push 0x06
        Push(c, 0x3u);  // 0043B91E push 0x03
        c.ecx = c.esp + 0x18u;  // 0043B920 lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x0043B929);  // 0043B924 call 0x0045C620
        c.esi = R32(c.esp + 0x10u);  // 0043B929 mov esi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F6E24u));  // 0043B92D movss xmm0, dword ptr [0x007F6E24]
    ua = R32(c.esp + 0x24u); ub = 0x3u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043B93A movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6E20u));  // 0043B940 movss xmm0, dword ptr [0x007F6E20]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043B948 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6E1Cu));  // 0043B94E movss xmm0, dword ptr [0x007F6E1C]
    W32(c.esi + 0x8u, 0x33AA34u);  // 0043B956 mov dword ptr [esi+0x08], 0x33AA34
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043B95D movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043B963 jnbe 0x0043B976
        Push(c, 0x7u);  // 0043B965 push 0x07
        Push(c, 0x4u);  // 0043B967 push 0x04
        c.ecx = c.esp + 0x24u;  // 0043B969 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x0043B972);  // 0043B96D call 0x0045CDE0
        c.edi = R32(c.esp + 0x1Cu);  // 0043B972 mov edi, [esp+0x1C]
    }
    c.ecx = R32(c.esp + 0x40u);  // 0043B976 mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 0043B97A mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 0043B97E mov eax, [esp+0x48]
    W32(c.edi + 0x24u, c.ecx);  // 0043B982 mov [edi+0x24], ecx
    W32(c.edi + 0x28u, c.edx);  // 0043B985 mov [edi+0x28], edx
    W32(c.edi + 0x2Cu, c.eax);  // 0043B988 mov [edi+0x2C], eax
    if (R32(c.esp + 0x18u) <= 0x3u) {  // 0043B990 jnbe 0x0043B9A3
        Push(c, 0x7u);  // 0043B992 push 0x07
        Push(c, 0x4u);  // 0043B994 push 0x04
        c.ecx = c.esp + 0x18u;  // 0043B996 lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x0043B99F);  // 0043B99A call 0x0045C620
        c.esi = R32(c.esp + 0x10u);  // 0043B99F mov esi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F6E18u));  // 0043B9A3 movss xmm0, dword ptr [0x007F6E18]
    ua = R32(c.esp + 0x24u); ub = 0x4u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043B9B0 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6E14u));  // 0043B9B6 movss xmm0, dword ptr [0x007F6E14]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043B9BE movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6E10u));  // 0043B9C4 movss xmm0, dword ptr [0x007F6E10]
    W32(c.esi + 0xCu, 0x6488A13u);  // 0043B9CC mov dword ptr [esi+0x0C], 0x6488A13
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043B9D3 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043B9D9 jnbe 0x0043B9EC
        Push(c, 0x8u);  // 0043B9DB push 0x08
        Push(c, 0x5u);  // 0043B9DD push 0x05
        c.ecx = c.esp + 0x24u;  // 0043B9DF lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x0043B9E8);  // 0043B9E3 call 0x0045CDE0
        c.edi = R32(c.esp + 0x1Cu);  // 0043B9E8 mov edi, [esp+0x1C]
    }
    c.ecx = R32(c.esp + 0x40u);  // 0043B9EC mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 0043B9F0 mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 0043B9F4 mov eax, [esp+0x48]
    W32(c.edi + 0x30u, c.ecx);  // 0043B9F8 mov [edi+0x30], ecx
    W32(c.edi + 0x34u, c.edx);  // 0043B9FB mov [edi+0x34], edx
    W32(c.edi + 0x38u, c.eax);  // 0043B9FE mov [edi+0x38], eax
    if (R32(c.esp + 0x18u) <= 0x4u) {  // 0043BA06 jnbe 0x0043BA19
        Push(c, 0x8u);  // 0043BA08 push 0x08
        Push(c, 0x5u);  // 0043BA0A push 0x05
        c.ecx = c.esp + 0x18u;  // 0043BA0C lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x0043BA15);  // 0043BA10 call 0x0045C620
        c.esi = R32(c.esp + 0x10u);  // 0043BA15 mov esi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F6E0Cu));  // 0043BA19 movss xmm0, dword ptr [0x007F6E0C]
    ua = R32(c.esp + 0x24u); ub = 0x5u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043BA26 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6E08u));  // 0043BA2C movss xmm0, dword ptr [0x007F6E08]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043BA34 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6E04u));  // 0043BA3A movss xmm0, dword ptr [0x007F6E04]
    W32(c.esi + 0x10u, 0x6488A13u);  // 0043BA42 mov dword ptr [esi+0x10], 0x6488A13
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043BA49 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043BA4F jnbe 0x0043BA62
        Push(c, 0x9u);  // 0043BA51 push 0x09
        Push(c, 0x6u);  // 0043BA53 push 0x06
        c.ecx = c.esp + 0x24u;  // 0043BA55 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x0043BA5E);  // 0043BA59 call 0x0045CDE0
        c.edi = R32(c.esp + 0x1Cu);  // 0043BA5E mov edi, [esp+0x1C]
    }
    c.ecx = R32(c.esp + 0x40u);  // 0043BA62 mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 0043BA66 mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 0043BA6A mov eax, [esp+0x48]
    W32(c.edi + 0x3Cu, c.ecx);  // 0043BA6E mov [edi+0x3C], ecx
    W32(c.edi + 0x40u, c.edx);  // 0043BA71 mov [edi+0x40], edx
    W32(c.edi + 0x44u, c.eax);  // 0043BA74 mov [edi+0x44], eax
    if (R32(c.esp + 0x18u) <= 0x5u) {  // 0043BA7C jnbe 0x0043BA8F
        Push(c, 0x9u);  // 0043BA7E push 0x09
        Push(c, 0x6u);  // 0043BA80 push 0x06
        c.ecx = c.esp + 0x18u;  // 0043BA82 lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x0043BA8B);  // 0043BA86 call 0x0045C620
        c.esi = R32(c.esp + 0x10u);  // 0043BA8B mov esi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F6E00u));  // 0043BA8F movss xmm0, dword ptr [0x007F6E00]
    ua = R32(c.esp + 0x24u); ub = 0x6u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043BA9C movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6DFCu));  // 0043BAA2 movss xmm0, dword ptr [0x007F6DFC]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043BAAA movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6DF8u));  // 0043BAB0 movss xmm0, dword ptr [0x007F6DF8]
    W32(c.esi + 0x14u, 0x6488A13u);  // 0043BAB8 mov dword ptr [esi+0x14], 0x6488A13
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043BABF movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043BAC5 jnbe 0x0043BAD8
        Push(c, 0xAu);  // 0043BAC7 push 0x0A
        Push(c, 0x7u);  // 0043BAC9 push 0x07
        c.ecx = c.esp + 0x24u;  // 0043BACB lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x0043BAD4);  // 0043BACF call 0x0045CDE0
        c.edi = R32(c.esp + 0x1Cu);  // 0043BAD4 mov edi, [esp+0x1C]
    }
    c.ecx = R32(c.esp + 0x40u);  // 0043BAD8 mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 0043BADC mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 0043BAE0 mov eax, [esp+0x48]
    W32(c.edi + 0x48u, c.ecx);  // 0043BAE4 mov [edi+0x48], ecx
    W32(c.edi + 0x4Cu, c.edx);  // 0043BAE7 mov [edi+0x4C], edx
    W32(c.edi + 0x50u, c.eax);  // 0043BAEA mov [edi+0x50], eax
    if (R32(c.esp + 0x18u) <= 0x6u) {  // 0043BAF2 jnbe 0x0043BB05
        Push(c, 0xAu);  // 0043BAF4 push 0x0A
        Push(c, 0x7u);  // 0043BAF6 push 0x07
        c.ecx = c.esp + 0x18u;  // 0043BAF8 lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x0043BB01);  // 0043BAFC call 0x0045C620
        c.esi = R32(c.esp + 0x10u);  // 0043BB01 mov esi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F6DF4u));  // 0043BB05 movss xmm0, dword ptr [0x007F6DF4]
    ua = R32(c.esp + 0x24u); ub = 0x7u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043BB12 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6DF0u));  // 0043BB18 movss xmm0, dword ptr [0x007F6DF0]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043BB20 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6DECu));  // 0043BB26 movss xmm0, dword ptr [0x007F6DEC]
    W32(c.esi + 0x18u, 0x6488A13u);  // 0043BB2E mov dword ptr [esi+0x18], 0x6488A13
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043BB35 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043BB3B jnbe 0x0043BB4E
        Push(c, 0xBu);  // 0043BB3D push 0x0B
        Push(c, 0x8u);  // 0043BB3F push 0x08
        c.ecx = c.esp + 0x24u;  // 0043BB41 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x0043BB4A);  // 0043BB45 call 0x0045CDE0
        c.edi = R32(c.esp + 0x1Cu);  // 0043BB4A mov edi, [esp+0x1C]
    }
    c.ecx = R32(c.esp + 0x40u);  // 0043BB4E mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 0043BB52 mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 0043BB56 mov eax, [esp+0x48]
    W32(c.edi + 0x54u, c.ecx);  // 0043BB5A mov [edi+0x54], ecx
    W32(c.edi + 0x58u, c.edx);  // 0043BB5D mov [edi+0x58], edx
    W32(c.edi + 0x5Cu, c.eax);  // 0043BB60 mov [edi+0x5C], eax
    if (R32(c.esp + 0x18u) <= 0x7u) {  // 0043BB68 jnbe 0x0043BB7B
        Push(c, 0xBu);  // 0043BB6A push 0x0B
        Push(c, 0x8u);  // 0043BB6C push 0x08
        c.ecx = c.esp + 0x18u;  // 0043BB6E lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x0043BB77);  // 0043BB72 call 0x0045C620
        c.esi = R32(c.esp + 0x10u);  // 0043BB77 mov esi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F6DE8u));  // 0043BB7B movss xmm0, dword ptr [0x007F6DE8]
    ua = R32(c.esp + 0x24u); ub = 0x8u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043BB88 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6DE4u));  // 0043BB8E movss xmm0, dword ptr [0x007F6DE4]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043BB96 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6DE0u));  // 0043BB9C movss xmm0, dword ptr [0x007F6DE0]
    W32(c.esi + 0x1Cu, 0x6488A13u);  // 0043BBA4 mov dword ptr [esi+0x1C], 0x6488A13
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043BBAB movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043BBB1 jnbe 0x0043BBC4
        Push(c, 0xCu);  // 0043BBB3 push 0x0C
        Push(c, 0x9u);  // 0043BBB5 push 0x09
        c.ecx = c.esp + 0x24u;  // 0043BBB7 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x0043BBC0);  // 0043BBBB call 0x0045CDE0
        c.edi = R32(c.esp + 0x1Cu);  // 0043BBC0 mov edi, [esp+0x1C]
    }
    c.ecx = R32(c.esp + 0x40u);  // 0043BBC4 mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 0043BBC8 mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 0043BBCC mov eax, [esp+0x48]
    W32(c.edi + 0x60u, c.ecx);  // 0043BBD0 mov [edi+0x60], ecx
    W32(c.edi + 0x64u, c.edx);  // 0043BBD3 mov [edi+0x64], edx
    W32(c.edi + 0x68u, c.eax);  // 0043BBD6 mov [edi+0x68], eax
    if (R32(c.esp + 0x18u) <= 0x8u) {  // 0043BBDE jnbe 0x0043BBF1
        Push(c, 0xCu);  // 0043BBE0 push 0x0C
        Push(c, 0x9u);  // 0043BBE2 push 0x09
        c.ecx = c.esp + 0x18u;  // 0043BBE4 lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x0043BBED);  // 0043BBE8 call 0x0045C620
        c.esi = R32(c.esp + 0x10u);  // 0043BBED mov esi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F6DDCu));  // 0043BBF1 movss xmm0, dword ptr [0x007F6DDC]
    ua = R32(c.esp + 0x24u); ub = 0x9u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043BBFE movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6DD8u));  // 0043BC04 movss xmm0, dword ptr [0x007F6DD8]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043BC0C movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6DD4u));  // 0043BC12 movss xmm0, dword ptr [0x007F6DD4]
    W32(c.esi + 0x20u, 0x33AA34u);  // 0043BC1A mov dword ptr [esi+0x20], 0x33AA34
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043BC21 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043BC27 jnbe 0x0043BC3A
        Push(c, 0xDu);  // 0043BC29 push 0x0D
        Push(c, 0xAu);  // 0043BC2B push 0x0A
        c.ecx = c.esp + 0x24u;  // 0043BC2D lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x0043BC36);  // 0043BC31 call 0x0045CDE0
        c.edi = R32(c.esp + 0x1Cu);  // 0043BC36 mov edi, [esp+0x1C]
    }
    c.ecx = R32(c.esp + 0x40u);  // 0043BC3A mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 0043BC3E mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 0043BC42 mov eax, [esp+0x48]
    W32(c.edi + 0x6Cu, c.ecx);  // 0043BC46 mov [edi+0x6C], ecx
    W32(c.edi + 0x70u, c.edx);  // 0043BC49 mov [edi+0x70], edx
    W32(c.edi + 0x74u, c.eax);  // 0043BC4C mov [edi+0x74], eax
    if (R32(c.esp + 0x18u) <= 0x9u) {  // 0043BC54 jnbe 0x0043BC67
        Push(c, 0xDu);  // 0043BC56 push 0x0D
        Push(c, 0xAu);  // 0043BC58 push 0x0A
        c.ecx = c.esp + 0x18u;  // 0043BC5A lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x0043BC63);  // 0043BC5E call 0x0045C620
        c.esi = R32(c.esp + 0x10u);  // 0043BC63 mov esi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F6DD0u));  // 0043BC67 movss xmm0, dword ptr [0x007F6DD0]
    ua = R32(c.esp + 0x24u); ub = 0xAu;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043BC74 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6DCCu));  // 0043BC7A movss xmm0, dword ptr [0x007F6DCC]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043BC82 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6DC8u));  // 0043BC88 movss xmm0, dword ptr [0x007F6DC8]
    W32(c.esi + 0x24u, 0x33AA34u);  // 0043BC90 mov dword ptr [esi+0x24], 0x33AA34
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043BC97 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043BC9D jnbe 0x0043BCB0
        Push(c, 0xEu);  // 0043BC9F push 0x0E
        Push(c, 0xBu);  // 0043BCA1 push 0x0B
        c.ecx = c.esp + 0x24u;  // 0043BCA3 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x0043BCAC);  // 0043BCA7 call 0x0045CDE0
        c.edi = R32(c.esp + 0x1Cu);  // 0043BCAC mov edi, [esp+0x1C]
    }
    c.ecx = R32(c.esp + 0x40u);  // 0043BCB0 mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 0043BCB4 mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 0043BCB8 mov eax, [esp+0x48]
    W32(c.edi + 0x78u, c.ecx);  // 0043BCBC mov [edi+0x78], ecx
    W32(c.edi + 0x7Cu, c.edx);  // 0043BCBF mov [edi+0x7C], edx
    W32(c.edi + 0x80u, c.eax);  // 0043BCC2 mov [edi+0x80], eax
    if (R32(c.esp + 0x18u) <= 0xAu) {  // 0043BCCD jnbe 0x0043BCE0
        Push(c, 0xEu);  // 0043BCCF push 0x0E
        Push(c, 0xBu);  // 0043BCD1 push 0x0B
        c.ecx = c.esp + 0x18u;  // 0043BCD3 lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x0043BCDC);  // 0043BCD7 call 0x0045C620
        c.esi = R32(c.esp + 0x10u);  // 0043BCDC mov esi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F6DC4u));  // 0043BCE0 movss xmm0, dword ptr [0x007F6DC4]
    ua = R32(c.esp + 0x24u); ub = 0xBu;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043BCED movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6DC0u));  // 0043BCF3 movss xmm0, dword ptr [0x007F6DC0]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043BCFB movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6DBCu));  // 0043BD01 movss xmm0, dword ptr [0x007F6DBC]
    W32(c.esi + 0x28u, 0x33AA34u);  // 0043BD09 mov dword ptr [esi+0x28], 0x33AA34
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043BD10 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043BD16 jnbe 0x0043BD29
        Push(c, 0xFu);  // 0043BD18 push 0x0F
        Push(c, 0xCu);  // 0043BD1A push 0x0C
        c.ecx = c.esp + 0x24u;  // 0043BD1C lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x0043BD25);  // 0043BD20 call 0x0045CDE0
        c.edi = R32(c.esp + 0x1Cu);  // 0043BD25 mov edi, [esp+0x1C]
    }
    c.ecx = R32(c.esp + 0x40u);  // 0043BD29 mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 0043BD2D mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 0043BD31 mov eax, [esp+0x48]
    W32(c.edi + 0x84u, c.ecx);  // 0043BD35 mov [edi+0x84], ecx
    W32(c.edi + 0x88u, c.edx);  // 0043BD3B mov [edi+0x88], edx
    W32(c.edi + 0x8Cu, c.eax);  // 0043BD41 mov [edi+0x8C], eax
    if (R32(c.esp + 0x18u) <= 0xBu) {  // 0043BD4C jnbe 0x0043BD5F
        Push(c, 0xFu);  // 0043BD4E push 0x0F
        Push(c, 0xCu);  // 0043BD50 push 0x0C
        c.ecx = c.esp + 0x18u;  // 0043BD52 lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x0043BD5B);  // 0043BD56 call 0x0045C620
        c.esi = R32(c.esp + 0x10u);  // 0043BD5B mov esi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F6DB8u));  // 0043BD5F movss xmm0, dword ptr [0x007F6DB8]
    ua = R32(c.esp + 0x24u); ub = 0xCu;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043BD6C movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6DB4u));  // 0043BD72 movss xmm0, dword ptr [0x007F6DB4]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043BD7A movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6DB0u));  // 0043BD80 movss xmm0, dword ptr [0x007F6DB0]
    W32(c.esi + 0x2Cu, 0x6488A13u);  // 0043BD88 mov dword ptr [esi+0x2C], 0x6488A13
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043BD8F movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043BD95 jnbe 0x0043BDA8
        Push(c, 0x10u);  // 0043BD97 push 0x10
        Push(c, 0xDu);  // 0043BD99 push 0x0D
        c.ecx = c.esp + 0x24u;  // 0043BD9B lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x0043BDA4);  // 0043BD9F call 0x0045CDE0
        c.edi = R32(c.esp + 0x1Cu);  // 0043BDA4 mov edi, [esp+0x1C]
    }
    c.ecx = R32(c.esp + 0x40u);  // 0043BDA8 mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 0043BDAC mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 0043BDB0 mov eax, [esp+0x48]
    W32(c.edi + 0x90u, c.ecx);  // 0043BDB4 mov [edi+0x90], ecx
    W32(c.edi + 0x94u, c.edx);  // 0043BDBA mov [edi+0x94], edx
    W32(c.edi + 0x98u, c.eax);  // 0043BDC0 mov [edi+0x98], eax
    if (R32(c.esp + 0x18u) <= 0xCu) {  // 0043BDCB jnbe 0x0043BDDE
        Push(c, 0x10u);  // 0043BDCD push 0x10
        Push(c, 0xDu);  // 0043BDCF push 0x0D
        c.ecx = c.esp + 0x18u;  // 0043BDD1 lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x0043BDDA);  // 0043BDD5 call 0x0045C620
        c.esi = R32(c.esp + 0x10u);  // 0043BDDA mov esi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F6DACu));  // 0043BDDE movss xmm0, dword ptr [0x007F6DAC]
    ua = R32(c.esp + 0x24u); ub = 0xDu;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043BDEB movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6DA8u));  // 0043BDF1 movss xmm0, dword ptr [0x007F6DA8]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043BDF9 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6DA4u));  // 0043BDFF movss xmm0, dword ptr [0x007F6DA4]
    W32(c.esi + 0x30u, 0x6488A13u);  // 0043BE07 mov dword ptr [esi+0x30], 0x6488A13
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043BE0E movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043BE14 jnbe 0x0043BE27
        Push(c, 0x11u);  // 0043BE16 push 0x11
        Push(c, 0xEu);  // 0043BE18 push 0x0E
        c.ecx = c.esp + 0x24u;  // 0043BE1A lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x0043BE23);  // 0043BE1E call 0x0045CDE0
        c.edi = R32(c.esp + 0x1Cu);  // 0043BE23 mov edi, [esp+0x1C]
    }
    c.ecx = R32(c.esp + 0x40u);  // 0043BE27 mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 0043BE2B mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 0043BE2F mov eax, [esp+0x48]
    W32(c.edi + 0x9Cu, c.ecx);  // 0043BE33 mov [edi+0x9C], ecx
    W32(c.edi + 0xA0u, c.edx);  // 0043BE39 mov [edi+0xA0], edx
    W32(c.edi + 0xA4u, c.eax);  // 0043BE3F mov [edi+0xA4], eax
    if (R32(c.esp + 0x18u) <= 0xDu) {  // 0043BE4A jnbe 0x0043BE5D
        Push(c, 0x11u);  // 0043BE4C push 0x11
        Push(c, 0xEu);  // 0043BE4E push 0x0E
        c.ecx = c.esp + 0x18u;  // 0043BE50 lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x0043BE59);  // 0043BE54 call 0x0045C620
        c.esi = R32(c.esp + 0x10u);  // 0043BE59 mov esi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F6DA0u));  // 0043BE5D movss xmm0, dword ptr [0x007F6DA0]
    ua = R32(c.esp + 0x24u); ub = 0xEu;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043BE6A movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6D9Cu));  // 0043BE70 movss xmm0, dword ptr [0x007F6D9C]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043BE78 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6D98u));  // 0043BE7E movss xmm0, dword ptr [0x007F6D98]
    W32(c.esi + 0x34u, 0x6488A13u);  // 0043BE86 mov dword ptr [esi+0x34], 0x6488A13
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043BE8D movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043BE93 jnbe 0x0043BEA6
        Push(c, 0x12u);  // 0043BE95 push 0x12
        Push(c, 0xFu);  // 0043BE97 push 0x0F
        c.ecx = c.esp + 0x24u;  // 0043BE99 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x0043BEA2);  // 0043BE9D call 0x0045CDE0
        c.edi = R32(c.esp + 0x1Cu);  // 0043BEA2 mov edi, [esp+0x1C]
    }
    c.ecx = R32(c.esp + 0x40u);  // 0043BEA6 mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 0043BEAA mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 0043BEAE mov eax, [esp+0x48]
    W32(c.edi + 0xA8u, c.ecx);  // 0043BEB2 mov [edi+0xA8], ecx
    W32(c.edi + 0xACu, c.edx);  // 0043BEB8 mov [edi+0xAC], edx
    W32(c.edi + 0xB0u, c.eax);  // 0043BEBE mov [edi+0xB0], eax
    if (R32(c.esp + 0x18u) <= 0xEu) {  // 0043BEC9 jnbe 0x0043BEDC
        Push(c, 0x12u);  // 0043BECB push 0x12
        Push(c, 0xFu);  // 0043BECD push 0x0F
        c.ecx = c.esp + 0x18u;  // 0043BECF lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x0043BED8);  // 0043BED3 call 0x0045C620
        c.esi = R32(c.esp + 0x10u);  // 0043BED8 mov esi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F6D94u));  // 0043BEDC movss xmm0, dword ptr [0x007F6D94]
    ua = R32(c.esp + 0x24u); ub = 0xFu;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043BEE9 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6D90u));  // 0043BEEF movss xmm0, dword ptr [0x007F6D90]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043BEF7 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6D8Cu));  // 0043BEFD movss xmm0, dword ptr [0x007F6D8C]
    W32(c.esi + 0x38u, 0x6488A13u);  // 0043BF05 mov dword ptr [esi+0x38], 0x6488A13
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043BF0C movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043BF12 jnbe 0x0043BF25
        Push(c, 0x13u);  // 0043BF14 push 0x13
        Push(c, 0x10u);  // 0043BF16 push 0x10
        c.ecx = c.esp + 0x24u;  // 0043BF18 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x0043BF21);  // 0043BF1C call 0x0045CDE0
        c.edi = R32(c.esp + 0x1Cu);  // 0043BF21 mov edi, [esp+0x1C]
    }
    c.ecx = R32(c.esp + 0x40u);  // 0043BF25 mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 0043BF29 mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 0043BF2D mov eax, [esp+0x48]
    W32(c.edi + 0xB4u, c.ecx);  // 0043BF31 mov [edi+0xB4], ecx
    W32(c.edi + 0xB8u, c.edx);  // 0043BF37 mov [edi+0xB8], edx
    W32(c.edi + 0xBCu, c.eax);  // 0043BF3D mov [edi+0xBC], eax
    if (R32(c.esp + 0x18u) <= 0xFu) {  // 0043BF48 jnbe 0x0043BF5B
        Push(c, 0x13u);  // 0043BF4A push 0x13
        Push(c, 0x10u);  // 0043BF4C push 0x10
        c.ecx = c.esp + 0x18u;  // 0043BF4E lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x0043BF57);  // 0043BF52 call 0x0045C620
        c.esi = R32(c.esp + 0x10u);  // 0043BF57 mov esi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F6D88u));  // 0043BF5B movss xmm0, dword ptr [0x007F6D88]
    ua = R32(c.esp + 0x24u); ub = 0x10u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043BF68 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6D84u));  // 0043BF6E movss xmm0, dword ptr [0x007F6D84]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043BF76 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6D80u));  // 0043BF7C movss xmm0, dword ptr [0x007F6D80]
    W32(c.esi + 0x3Cu, 0x6488A13u);  // 0043BF84 mov dword ptr [esi+0x3C], 0x6488A13
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043BF8B movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043BF91 jnbe 0x0043BFA4
        Push(c, 0x14u);  // 0043BF93 push 0x14
        Push(c, 0x11u);  // 0043BF95 push 0x11
        c.ecx = c.esp + 0x24u;  // 0043BF97 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x0043BFA0);  // 0043BF9B call 0x0045CDE0
        c.edi = R32(c.esp + 0x1Cu);  // 0043BFA0 mov edi, [esp+0x1C]
    }
    c.ecx = R32(c.esp + 0x40u);  // 0043BFA4 mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 0043BFA8 mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 0043BFAC mov eax, [esp+0x48]
    W32(c.edi + 0xC0u, c.ecx);  // 0043BFB0 mov [edi+0xC0], ecx
    W32(c.edi + 0xC4u, c.edx);  // 0043BFB6 mov [edi+0xC4], edx
    W32(c.edi + 0xC8u, c.eax);  // 0043BFBC mov [edi+0xC8], eax
    if (R32(c.esp + 0x18u) <= 0x10u) {  // 0043BFC7 jnbe 0x0043BFDA
        Push(c, 0x14u);  // 0043BFC9 push 0x14
        Push(c, 0x11u);  // 0043BFCB push 0x11
        c.ecx = c.esp + 0x18u;  // 0043BFCD lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x0043BFD6);  // 0043BFD1 call 0x0045C620
        c.esi = R32(c.esp + 0x10u);  // 0043BFD6 mov esi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F6D7Cu));  // 0043BFDA movss xmm0, dword ptr [0x007F6D7C]
    ua = R32(c.esp + 0x24u); ub = 0x11u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043BFE7 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6D78u));  // 0043BFED movss xmm0, dword ptr [0x007F6D78]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043BFF5 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6D74u));  // 0043BFFB movss xmm0, dword ptr [0x007F6D74]
    W32(c.esi + 0x40u, 0x6488A13u);  // 0043C003 mov dword ptr [esi+0x40], 0x6488A13
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043C00A movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043C010 jnbe 0x0043C023
        Push(c, 0x15u);  // 0043C012 push 0x15
        Push(c, 0x12u);  // 0043C014 push 0x12
        c.ecx = c.esp + 0x24u;  // 0043C016 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x0043C01F);  // 0043C01A call 0x0045CDE0
        c.edi = R32(c.esp + 0x1Cu);  // 0043C01F mov edi, [esp+0x1C]
    }
    c.ecx = R32(c.esp + 0x40u);  // 0043C023 mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 0043C027 mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 0043C02B mov eax, [esp+0x48]
    W32(c.edi + 0xCCu, c.ecx);  // 0043C02F mov [edi+0xCC], ecx
    W32(c.edi + 0xD0u, c.edx);  // 0043C035 mov [edi+0xD0], edx
    W32(c.edi + 0xD4u, c.eax);  // 0043C03B mov [edi+0xD4], eax
    if (R32(c.esp + 0x18u) <= 0x11u) {  // 0043C046 jnbe 0x0043C059
        Push(c, 0x15u);  // 0043C048 push 0x15
        Push(c, 0x12u);  // 0043C04A push 0x12
        c.ecx = c.esp + 0x18u;  // 0043C04C lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x0043C055);  // 0043C050 call 0x0045C620
        c.esi = R32(c.esp + 0x10u);  // 0043C055 mov esi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F6D70u));  // 0043C059 movss xmm0, dword ptr [0x007F6D70]
    ua = R32(c.esp + 0x24u); ub = 0x12u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043C066 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6D6Cu));  // 0043C06C movss xmm0, dword ptr [0x007F6D6C]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043C074 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6D68u));  // 0043C07A movss xmm0, dword ptr [0x007F6D68]
    W32(c.esi + 0x44u, 0x6488A13u);  // 0043C082 mov dword ptr [esi+0x44], 0x6488A13
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043C089 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043C08F jnbe 0x0043C0A2
        Push(c, 0x16u);  // 0043C091 push 0x16
        Push(c, 0x13u);  // 0043C093 push 0x13
        c.ecx = c.esp + 0x24u;  // 0043C095 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x0043C09E);  // 0043C099 call 0x0045CDE0
        c.edi = R32(c.esp + 0x1Cu);  // 0043C09E mov edi, [esp+0x1C]
    }
    c.ecx = R32(c.esp + 0x40u);  // 0043C0A2 mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 0043C0A6 mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 0043C0AA mov eax, [esp+0x48]
    W32(c.edi + 0xD8u, c.ecx);  // 0043C0AE mov [edi+0xD8], ecx
    W32(c.edi + 0xDCu, c.edx);  // 0043C0B4 mov [edi+0xDC], edx
    W32(c.edi + 0xE0u, c.eax);  // 0043C0BA mov [edi+0xE0], eax
    if (R32(c.esp + 0x18u) <= 0x12u) {  // 0043C0C5 jnbe 0x0043C0D8
        Push(c, 0x16u);  // 0043C0C7 push 0x16
        Push(c, 0x13u);  // 0043C0C9 push 0x13
        c.ecx = c.esp + 0x18u;  // 0043C0CB lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x0043C0D4);  // 0043C0CF call 0x0045C620
        c.esi = R32(c.esp + 0x10u);  // 0043C0D4 mov esi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F6D64u));  // 0043C0D8 movss xmm0, dword ptr [0x007F6D64]
    ua = R32(c.esp + 0x24u); ub = 0x13u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043C0E5 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6D60u));  // 0043C0EB movss xmm0, dword ptr [0x007F6D60]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043C0F3 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6D5Cu));  // 0043C0F9 movss xmm0, dword ptr [0x007F6D5C]
    W32(c.esi + 0x48u, 0x6488A13u);  // 0043C101 mov dword ptr [esi+0x48], 0x6488A13
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043C108 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043C10E jnbe 0x0043C121
        Push(c, 0x17u);  // 0043C110 push 0x17
        Push(c, 0x14u);  // 0043C112 push 0x14
        c.ecx = c.esp + 0x24u;  // 0043C114 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x0043C11D);  // 0043C118 call 0x0045CDE0
        c.edi = R32(c.esp + 0x1Cu);  // 0043C11D mov edi, [esp+0x1C]
    }
    c.ecx = R32(c.esp + 0x40u);  // 0043C121 mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 0043C125 mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 0043C129 mov eax, [esp+0x48]
    W32(c.edi + 0xE4u, c.ecx);  // 0043C12D mov [edi+0xE4], ecx
    W32(c.edi + 0xE8u, c.edx);  // 0043C133 mov [edi+0xE8], edx
    W32(c.edi + 0xECu, c.eax);  // 0043C139 mov [edi+0xEC], eax
    if (R32(c.esp + 0x18u) <= 0x13u) {  // 0043C144 jnbe 0x0043C157
        Push(c, 0x17u);  // 0043C146 push 0x17
        Push(c, 0x14u);  // 0043C148 push 0x14
        c.ecx = c.esp + 0x18u;  // 0043C14A lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x0043C153);  // 0043C14E call 0x0045C620
        c.esi = R32(c.esp + 0x10u);  // 0043C153 mov esi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F6D58u));  // 0043C157 movss xmm0, dword ptr [0x007F6D58]
    ua = R32(c.esp + 0x24u); ub = 0x14u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043C164 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6D54u));  // 0043C16A movss xmm0, dword ptr [0x007F6D54]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043C172 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6D50u));  // 0043C178 movss xmm0, dword ptr [0x007F6D50]
    W32(c.esi + 0x4Cu, 0x6488A13u);  // 0043C180 mov dword ptr [esi+0x4C], 0x6488A13
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043C187 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043C18D jnbe 0x0043C1A0
        Push(c, 0x18u);  // 0043C18F push 0x18
        Push(c, 0x15u);  // 0043C191 push 0x15
        c.ecx = c.esp + 0x24u;  // 0043C193 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x0043C19C);  // 0043C197 call 0x0045CDE0
        c.edi = R32(c.esp + 0x1Cu);  // 0043C19C mov edi, [esp+0x1C]
    }
    c.ecx = R32(c.esp + 0x40u);  // 0043C1A0 mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 0043C1A4 mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 0043C1A8 mov eax, [esp+0x48]
    W32(c.edi + 0xF0u, c.ecx);  // 0043C1AC mov [edi+0xF0], ecx
    W32(c.edi + 0xF4u, c.edx);  // 0043C1B2 mov [edi+0xF4], edx
    W32(c.edi + 0xF8u, c.eax);  // 0043C1B8 mov [edi+0xF8], eax
    if (R32(c.esp + 0x18u) <= 0x14u) {  // 0043C1C3 jnbe 0x0043C1D6
        Push(c, 0x18u);  // 0043C1C5 push 0x18
        Push(c, 0x15u);  // 0043C1C7 push 0x15
        c.ecx = c.esp + 0x18u;  // 0043C1C9 lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x0043C1D2);  // 0043C1CD call 0x0045C620
        c.esi = R32(c.esp + 0x10u);  // 0043C1D2 mov esi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F6D4Cu));  // 0043C1D6 movss xmm0, dword ptr [0x007F6D4C]
    ua = R32(c.esp + 0x24u); ub = 0x15u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043C1E3 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6D48u));  // 0043C1E9 movss xmm0, dword ptr [0x007F6D48]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043C1F1 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6D44u));  // 0043C1F7 movss xmm0, dword ptr [0x007F6D44]
    W32(c.esi + 0x50u, 0x6488A13u);  // 0043C1FF mov dword ptr [esi+0x50], 0x6488A13
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043C206 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043C20C jnbe 0x0043C21F
        Push(c, 0x19u);  // 0043C20E push 0x19
        Push(c, 0x16u);  // 0043C210 push 0x16
        c.ecx = c.esp + 0x24u;  // 0043C212 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x0043C21B);  // 0043C216 call 0x0045CDE0
        c.edi = R32(c.esp + 0x1Cu);  // 0043C21B mov edi, [esp+0x1C]
    }
    c.ecx = R32(c.esp + 0x40u);  // 0043C21F mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 0043C223 mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 0043C227 mov eax, [esp+0x48]
    W32(c.edi + 0xFCu, c.ecx);  // 0043C22B mov [edi+0xFC], ecx
    W32(c.edi + 0x100u, c.edx);  // 0043C231 mov [edi+0x100], edx
    W32(c.edi + 0x104u, c.eax);  // 0043C237 mov [edi+0x104], eax
    if (R32(c.esp + 0x18u) <= 0x15u) {  // 0043C242 jnbe 0x0043C255
        Push(c, 0x19u);  // 0043C244 push 0x19
        Push(c, 0x16u);  // 0043C246 push 0x16
        c.ecx = c.esp + 0x18u;  // 0043C248 lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x0043C251);  // 0043C24C call 0x0045C620
        c.esi = R32(c.esp + 0x10u);  // 0043C251 mov esi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F6D40u));  // 0043C255 movss xmm0, dword ptr [0x007F6D40]
    ua = R32(c.esp + 0x24u); ub = 0x16u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043C262 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6D3Cu));  // 0043C268 movss xmm0, dword ptr [0x007F6D3C]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043C270 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6D38u));  // 0043C276 movss xmm0, dword ptr [0x007F6D38]
    W32(c.esi + 0x54u, 0x6488A13u);  // 0043C27E mov dword ptr [esi+0x54], 0x6488A13
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043C285 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043C28B jnbe 0x0043C29E
        Push(c, 0x1Au);  // 0043C28D push 0x1A
        Push(c, 0x17u);  // 0043C28F push 0x17
        c.ecx = c.esp + 0x24u;  // 0043C291 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x0043C29A);  // 0043C295 call 0x0045CDE0
        c.edi = R32(c.esp + 0x1Cu);  // 0043C29A mov edi, [esp+0x1C]
    }
    c.ecx = R32(c.esp + 0x40u);  // 0043C29E mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 0043C2A2 mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 0043C2A6 mov eax, [esp+0x48]
    W32(c.edi + 0x108u, c.ecx);  // 0043C2AA mov [edi+0x108], ecx
    W32(c.edi + 0x10Cu, c.edx);  // 0043C2B0 mov [edi+0x10C], edx
    W32(c.edi + 0x110u, c.eax);  // 0043C2B6 mov [edi+0x110], eax
    if (R32(c.esp + 0x18u) > 0x16u) {  // 0043C2C1 jbe 0x0043C2C8
        c.eax = c.esi + 0x58u;  // 0043C2C3 lea eax, [esi+0x58]
        goto loc_0043C2DC;  // 0043C2C6 jmp 0x0043C2DC
    }
    Push(c, 0x1Au);  // 0043C2C8 push 0x1A
    Push(c, 0x17u);  // 0043C2CA push 0x17
    c.ecx = c.esp + 0x18u;  // 0043C2CC lea ecx, [esp+0x18]
    CallAt(c, 0x0045C620, 0x0043C2D5);  // 0043C2D0 call 0x0045C620
    c.eax = R32(c.esp + 0x10u);  // 0043C2D5 mov eax, [esp+0x10]
    c.eax = c.eax + 0x58u;  // 0043C2D9 add eax, 0x58
loc_0043C2DC:
    W32(c.eax, 0x6488A13u);  // 0043C2DC mov dword ptr [eax], 0x6488A13
loc_0043C2E2:
    c.ecx = R32(c.esp + 0x60u);  // 0043C2E2 mov ecx, [esp+0x60]
    Push(c, c.ecx);  // 0043C2E6 push ecx
    c.edx = c.esp + 0x2Cu;  // 0043C2E7 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0043C2EB push edx
    c.eax = c.esp + 0x18u;  // 0043C2EC lea eax, [esp+0x18]
    Push(c, c.eax);  // 0043C2F0 push eax
    c.ecx = c.esp + 0x40u;  // 0043C2F1 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 0043C2F5 push ecx
    c.edx = c.esp + 0x2Cu;  // 0043C2F6 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0043C2FA push edx
    Push(c, c.ecx);  // 0043C2FB push ecx
    c.ecx = R32(c.esp + 0x74u);  // 0043C2FC mov ecx, [esp+0x74]
    c.eax = c.esp;  // 0043C300 mov eax, esp
    W32(c.esp + 0x78u, c.esp);  // 0043C302 mov [esp+0x78], esp
    W32(c.eax, c.ecx);  // 0043C306 mov [eax], ecx
    CallAt(c, 0x00431840, 0x0043C30D);  // 0043C308 call 0x00431840
    c.eax = R32(c.esp + 0x40u);  // 0043C30D mov eax, [esp+0x40]
    c.esp = c.esp + 0x18u;  // 0043C311 add esp, 0x18
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x54u, uint8_t(0x3u));  // 0043C316 mov byte ptr [esp+0x54], 0x03
    if (ua != ub) {  // 0043C31B jz 0x0043C326
        Push(c, c.eax);  // 0043C31D push eax
        CallAt(c, 0x002F5E10, 0x0043C323);  // 0043C31E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0043C323 add esp, 0x04
    }
    ua = c.ebp; ub = c.ebx;
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 0043C328 mov byte ptr [esp+0x54], 0x02
    if (ua != ub) {  // 0043C32D jz 0x0043C338
        Push(c, c.ebp);  // 0043C32F push ebp
        CallAt(c, 0x002F5E10, 0x0043C335);  // 0043C330 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0043C335 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x10u);  // 0043C338 mov eax, [esp+0x10]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x54u, uint8_t(0x1u));  // 0043C33E mov byte ptr [esp+0x54], 0x01
    if (ua != ub) {  // 0043C343 jz 0x0043C34E
        Push(c, c.eax);  // 0043C345 push eax
        CallAt(c, 0x002F5E10, 0x0043C34B);  // 0043C346 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0043C34B add esp, 0x04
    }
    ua = c.edi; ub = c.ebx;
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 0043C350 mov byte ptr [esp+0x54], bl
    if (ua != ub) {  // 0043C354 jz 0x0043C35F
        Push(c, c.edi);  // 0043C356 push edi
        CallAt(c, 0x002F5E10, 0x0043C35C);  // 0043C357 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0043C35C add esp, 0x04
    }
    c.ecx = c.esp + 0x64u;  // 0043C35F lea ecx, [esp+0x64]
    W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 0043C363 mov dword ptr [esp+0x54], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0043C370);  // 0043C36B call 0x0011D640
    c.ecx = R32(c.esp + 0x4Cu);  // 0043C370 mov ecx, [esp+0x4C]
    c.edi = Pop(c);  // 0043C374 pop edi
    c.esi = Pop(c);  // 0043C375 pop esi
    c.ebp = Pop(c);  // 0043C376 pop ebp
    W32(c.fs_base, c.ecx);  // 0043C377 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0043C37E pop ebx
    c.esp = c.esp + 0x48u;  // 0043C37F add esp, 0x48
    return Ret(c);  // 0043C382 ret
}

// BroLvl_prologue_Event3To5Flow_WaitOnObjectLoop_4492C0 (004492C0): the texts event5_killspawner, event3_mg_chain, targetname, event3_chain6, event4_mg42_door_blocker, Pro_E04L01_KEL_ThoseSherm, event4_shutdown_drones3, event3_axis_group3, event3_allies_group1, event4_player_at_bridge, event3_axis_group2_ai, event3_allies_group1_ai, event4_mg42, event4_new_start_for_bazooka, 33CA, jl1040, event5_chain2; calls ScriptString_FromText, ScriptString_Release, BroScr_TriggerOff, Scr_StartThread_ent_vec_f_hash_PROLOGUE, Scr_WaitOnObject, Scr_WaitTill, DynArray_Resize, Scr_StartThread_ent_str_PROLOGUE, BroLvl_prologue_FriendlyChainThink, Scr_StartThread_ent_str_f_f_PROLOGUE, BroLvl_prologue_Event4TigerBomb, Scr_Wait; the script interface's 0x9221C4, 0x9224A4, 0x922928, 0x92216C, 0x9221CC, 0x922618, 0x9221A4, 0x922710, 0x92268C, 0x922570, 0x922170, 0x922540, 0x922DF4; a loop; an SEH frame
void BroLvl_prologue_Event3To5Flow_WaitOnObjectLoop_4492C0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004492C0 push 0xFFFFFFFF
    Push(c, 0x33D100u);  // 004492C2 push 0x33D100
    c.eax = R32(c.fs_base);  // 004492C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004492CD push eax
    W32(c.fs_base, c.esp);  // 004492CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 004492D5 sub esp, 0x20
    Push(c, c.ebx);  // 004492D8 push ebx
    Push(c, c.ebp);  // 004492D9 push ebp
    Push(c, c.esi);  // 004492DA push esi
    Push(c, c.edi);  // 004492DB push edi
    Push(c, 0x7F67CCu);  // 004492DC push 0x7F67CC
    c.ecx = c.esp + 0x18u;  // 004492E1 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004492EA);  // 004492E5 call 0x0011EB50
    c.ebx = 0u;  // 004492EA xor ebx, ebx
    Push(c, c.ebx);  // 004492EC push ebx
    Push(c, c.ebx);  // 004492ED push ebx
    Push(c, c.ebx);  // 004492EE push ebx
    c.eax = c.esp + 0x20u;  // 004492EF lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 004492F3 push 0xD786B4C
    Push(c, c.eax);  // 004492F8 push eax
    W32(c.esp + 0x4Cu, c.ebx);  // 004492F9 mov [esp+0x4C], ebx
    CallAt(c, R32(0x9221C4u), 0x00449303);  // 004492FD call [0x009221C4]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 00449303 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 00449306 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00449309 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 0044930D mov esi, eax
    W32(c.esp + 0x38u, c.ebp);  // 0044930F mov [esp+0x38], ebp
    CallAt(c, 0x0011D640, 0x00449318);  // 00449313 call 0x0011D640
    Push(c, c.ecx);  // 00449318 push ecx
    c.eax = c.esp;  // 00449319 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0044931B mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 0044931F mov [eax], esi
    CallAt(c, 0x0019B830, 0x00449326);  // 00449321 call 0x0019B830
    c.eax = R32(0x921CBCu);  // 00449326 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x4u;  // 0044932B add esp, 0x04
    if (c.eax != c.ebx) {  // 00449330 jz 0x00449337
        c.ecx = c.eax + 0x4u;  // 00449332 lea ecx, [eax+0x04]
        goto loc_00449339;  // 00449335 jmp 0x00449339
    }
    c.ecx = 0u;  // 00449337 xor ecx, ecx
loc_00449339:
    LoadSS(c, 0, R32(0x83EE48u));  // 00449339 movss xmm0, dword ptr [0x0083EE48]
    c.edx = c.esp + 0x18u;  // 00449341 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00449345 push edx
    c.eax = c.esp + 0x18u;  // 00449346 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0044934A push eax
    c.edx = c.esp + 0x2Cu;  // 0044934B lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0044934F push edx
    Push(c, c.ecx);  // 00449350 push ecx
    c.ecx = R32(c.ecx);  // 00449351 mov ecx, [ecx]
    c.eax = c.esp;  // 00449353 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00449355 mov [esp+0x2C], esp
    Push(c, 0x421B80u);  // 00449359 push 0x421B80
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0044935E movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x7F7FFCu));  // 00449364 movss xmm0, dword ptr [0x007F7FFC]
    Push(c, c.ebx);  // 0044936C push ebx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0044936D movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x7F7FF8u));  // 00449373 movss xmm0, dword ptr [0x007F7FF8]
    Push(c, c.ebx);  // 0044937B push ebx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0044937C movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x83EBC4u));  // 00449382 movss xmm0, dword ptr [0x0083EBC4]
    Push(c, c.ebx);  // 0044938A push ebx
    c.esi = 0x6D354D2u;  // 0044938B mov esi, 0x6D354D2
    Push(c, c.ebx);  // 00449390 push ebx
    W32(c.esp + 0x3Cu, c.esi);  // 00449391 mov [esp+0x3C], esi
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00449395 movss [esp+0x50], xmm0
    W32(c.eax, c.ecx);  // 0044939B mov [eax], ecx
    CallAt(c, 0x0045AD10, 0x004493A2);  // 0044939D call 0x0045AD10
    c.eax = R32(0x921CBCu);  // 004493A2 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x24u;  // 004493A7 add esp, 0x24
    if (c.eax != c.ebx) {  // 004493AC jz 0x004493B3
        c.ecx = c.eax + 0x4u;  // 004493AE lea ecx, [eax+0x04]
        goto loc_004493B5;  // 004493B1 jmp 0x004493B5
    }
    c.ecx = 0u;  // 004493B3 xor ecx, ecx
loc_004493B5:
    LoadSS(c, 0, R32(0x83EB90u));  // 004493B5 movss xmm0, dword ptr [0x0083EB90]
    c.edx = c.esp + 0x18u;  // 004493BD lea edx, [esp+0x18]
    Push(c, c.edx);  // 004493C1 push edx
    c.eax = c.esp + 0x18u;  // 004493C2 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004493C6 push eax
    c.edx = c.esp + 0x2Cu;  // 004493C7 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 004493CB push edx
    Push(c, c.ecx);  // 004493CC push ecx
    c.ecx = R32(c.ecx);  // 004493CD mov ecx, [ecx]
    c.eax = c.esp;  // 004493CF mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004493D1 mov [esp+0x2C], esp
    Push(c, 0x421B80u);  // 004493D5 push 0x421B80
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 004493DA movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x7F7FF4u));  // 004493E0 movss xmm0, dword ptr [0x007F7FF4]
    Push(c, c.ebx);  // 004493E8 push ebx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 004493E9 movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x7F7FF0u));  // 004493EF movss xmm0, dword ptr [0x007F7FF0]
    Push(c, c.ebx);  // 004493F7 push ebx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 004493F8 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x83EB00u));  // 004493FE movss xmm0, dword ptr [0x0083EB00]
    Push(c, c.ebx);  // 00449406 push ebx
    Push(c, c.ebx);  // 00449407 push ebx
    W32(c.esp + 0x3Cu, c.esi);  // 00449408 mov [esp+0x3C], esi
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0044940C movss [esp+0x50], xmm0
    W32(c.eax, c.ecx);  // 00449412 mov [eax], ecx
    CallAt(c, 0x0045AD10, 0x00449419);  // 00449414 call 0x0045AD10
    c.edx = R32(0x921CBCu);  // 00449419 mov edx, [0x00921CBC]
    W32(c.esp + 0x34u, c.ebx);  // 0044941F mov [esp+0x34], ebx
    c.eax = R32(c.edx + 0x864u);  // 00449423 mov eax, [edx+0x864]
    Push(c, c.ebx);  // 00449429 push ebx
    Push(c, c.eax);  // 0044942A push eax
    CallAt(c, R32(0x9224A4u), 0x00449431);  // 0044942B call [0x009224A4]
    c.eax = R32(0x921CBCu);  // 00449431 mov eax, [0x00921CBC]
    c.ecx = R32(c.eax + 0x864u);  // 00449436 mov ecx, [eax+0x864]
    Push(c, c.ecx);  // 0044943C push ecx
    CallAt(c, 0x0011E780, 0x00449442);  // 0044943D call 0x0011E780
    c.eax = R32(0x921CBCu);  // 00449442 mov eax, [0x00921CBC]
    c.ecx = R32(c.eax + 0x844u);  // 00449447 mov ecx, [eax+0x844]
    c.edi = 0x4E43DFD6u;  // 0044944D mov edi, 0x4E43DFD6
    c.esp = c.esp + 0x30u;  // 00449452 add esp, 0x30
    if (c.ecx == c.edi) goto loc_0044968C;  // 00449457 jz 0x0044968C
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x868u)));  // 0044945D mov cl, byte ptr [eax+0x868]
    if ((c.ecx & 0xFF) != 0) {  // 00449465 jz 0x004494BB
        Push(c, 0x7F7FE0u);  // 00449467 push 0x7F7FE0
        c.ecx = c.esp + 0x18u;  // 0044946C lea ecx, [esp+0x18]
        CallAt(c, 0x0011EB50, 0x00449475);  // 00449470 call 0x0011EB50
        Push(c, c.ebx);  // 00449475 push ebx
        Push(c, c.ebx);  // 00449476 push ebx
        Push(c, c.ebx);  // 00449477 push ebx
        c.edx = c.esp + 0x20u;  // 00449478 lea edx, [esp+0x20]
        Push(c, 0xD786B4Cu);  // 0044947C push 0xD786B4C
        Push(c, c.edx);  // 00449481 push edx
        W32(c.esp + 0x4Cu, 0x1u);  // 00449482 mov dword ptr [esp+0x4C], 0x01
        CallAt(c, R32(0x9221C4u), 0x00449490);  // 0044948A call [0x009221C4]
        c.esp = c.esp + 0x14u;  // 00449490 add esp, 0x14
        c.ecx = c.esp + 0x14u;  // 00449493 lea ecx, [esp+0x14]
        c.esi = c.eax;  // 00449497 mov esi, eax
        W32(c.esp + 0x38u, c.ebp);  // 00449499 mov [esp+0x38], ebp
        CallAt(c, 0x0011D640, 0x004494A2);  // 0044949D call 0x0011D640
        c.eax = 0xE2A210CFu;  // 004494A2 mov eax, 0xE2A210CF
        Push(c, c.eax);  // 004494A7 push eax
        Push(c, c.ecx);  // 004494A8 push ecx
        c.eax = c.esp;  // 004494A9 mov eax, esp
        W32(c.esp + 0x24u, c.esp);  // 004494AB mov [esp+0x24], esp
        W32(c.eax, c.esi);  // 004494AF mov [eax], esi
        CallAt(c, 0x0011E570, 0x004494B6);  // 004494B1 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 004494B6 add esp, 0x08
        goto loc_004494F0;  // 004494B9 jmp 0x004494F0
    }
    c.esi = R32(c.eax + 0x4u);  // 004494BB mov esi, [eax+0x04]
    Push(c, 0xCu);  // 004494BE push 0x0C
    CallAt(c, R32(0x922928u), 0x004494C6);  // 004494C0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004494C6 add esp, 0x04
    if (c.eax != c.ebx) {  // 004494CB jz 0x004494DF
        W32(c.eax, 0x7F5BA0u);  // 004494CD mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x42D2B0u);  // 004494D3 mov dword ptr [eax+0x04], 0x42D2B0
        W32(c.eax + 0x8u, c.esi);  // 004494DA mov [eax+0x08], esi
        goto loc_004494E1;  // 004494DD jmp 0x004494E1
    }
    c.eax = 0u;  // 004494DF xor eax, eax
loc_004494E1:
    Push(c, c.ebx);  // 004494E1 push ebx
    Push(c, c.eax);  // 004494E2 push eax
    Push(c, c.esi);  // 004494E3 push esi
    Push(c, c.ebx);  // 004494E4 push ebx
    Push(c, c.ebx);  // 004494E5 push ebx
    Push(c, c.ebx);  // 004494E6 push ebx
    CallAt(c, R32(0x92216Cu), 0x004494ED);  // 004494E7 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004494ED add esp, 0x18
loc_004494F0:
    Push(c, 0x82DDA8u);  // 004494F0 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 004494F5 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004494FE);  // 004494F9 call 0x0011EB50
    c.ebx = 0x2u;  // 004494FE mov ebx, 0x02
    Push(c, 0x7F7FD0u);  // 00449503 push 0x7F7FD0
    c.ecx = c.esp + 0x18u;  // 00449508 lea ecx, [esp+0x18]
    W32(c.esp + 0x3Cu, c.ebx);  // 0044950C mov [esp+0x3C], ebx
    CallAt(c, 0x0011EB50, 0x00449515);  // 00449510 call 0x0011EB50
    Push(c, 0x0u);  // 00449515 push 0x00
    Push(c, 0x0u);  // 00449517 push 0x00
    c.eax = c.esp + 0x20u;  // 00449519 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0044951D push eax
    c.ecx = c.esp + 0x20u;  // 0044951E lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00449522 push ecx
    W8(c.esp + 0x48u, uint8_t(0x3u));  // 00449523 mov byte ptr [esp+0x48], 0x03
    CallAt(c, R32(0x9221CCu), 0x0044952E);  // 00449528 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0044952E add esp, 0x10
    if (c.eax == c.ebp) {  // 00449533 jnz 0x00449537
        c.eax = 0u;  // 00449535 xor eax, eax
    }
    c.ecx = c.esp + 0x14u;  // 00449537 lea ecx, [esp+0x14]
    W32(c.esp + 0x10u, c.eax);  // 0044953B mov [esp+0x10], eax
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 0044953F mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x00449548);  // 00449543 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00449548 lea ecx, [esp+0x18]
    W32(c.esp + 0x38u, c.ebp);  // 0044954C mov [esp+0x38], ebp
    CallAt(c, 0x0011D640, 0x00449555);  // 00449550 call 0x0011D640
    c.eax = R32(0x921CD0u);  // 00449555 mov eax, [0x00921CD0]
    c.edx = c.esp + 0x10u;  // 0044955A lea edx, [esp+0x10]
    Push(c, c.edx);  // 0044955E push edx
    Push(c, c.eax);  // 0044955F push eax
    CallAt(c, R32(0x922618u), 0x00449566);  // 00449560 call [0x00922618]
    c.eax = R32(0x921CBCu);  // 00449566 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0044956B add esp, 0x08
    if (c.eax != 0) {  // 00449570 jz 0x00449577
        c.eax = c.eax + 0x4u;  // 00449572 add eax, 0x04
        goto loc_00449579;  // 00449575 jmp 0x00449579
    }
    c.eax = 0u;  // 00449577 xor eax, eax
loc_00449579:
    c.eax = R32(c.eax);  // 00449579 mov eax, [eax]
    Push(c, 0x6C01671u);  // 0044957B push 0x6C01671
    Push(c, c.eax);  // 00449580 push eax
    CallAt(c, R32(0x9221A4u), 0x00449587);  // 00449581 call [0x009221A4]
    c.ecx = R32(0x921CBCu);  // 00449587 mov ecx, [0x00921CBC]
    c.eax = R32(c.ecx + 0x888u);  // 0044958D mov eax, [ecx+0x888]
    c.edx = 0u;  // 00449593 xor edx, edx
    c.esp = c.esp + 0x8u;  // 00449595 add esp, 0x08
    SetLow8(c.edx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 0044959A setnle dl
    c.eax = c.edx;  // 0044959D mov eax, edx
    if (c.eax == 0) goto loc_0044964B;  // 004495A1 jz 0x0044964B
    c.ebp = 0u;  // 004495A7 xor ebp, ebp
    c.esi = 0x1u;  // 004495A9 mov esi, 0x01
    c.edi = c.edi;  // 004495AE mov edi, edi
loc_004495B0:
    c.eax = R32(c.ecx + 0x888u);  // 004495B0 mov eax, [ecx+0x888]
    c.edi = c.ecx + 0x880u;  // 004495B6 lea edi, [ecx+0x880]
    c.ebx = c.esi - 0x1u;  // 004495BC lea ebx, [esi-0x01]
    if (c.ebx >= c.eax) {  // 004495C1 jb 0x004495CF
        c.eax = c.esi + 0x3u;  // 004495C3 lea eax, [esi+0x03]
        Push(c, c.eax);  // 004495C6 push eax
        Push(c, c.esi);  // 004495C7 push esi
        c.ecx = c.edi;  // 004495C8 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004495CF);  // 004495CA call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004495CF mov eax, [edi]
    Push(c, 0x738B1A5u);  // 004495D1 push 0x738B1A5
    c.eax = c.eax + c.ebp;  // 004495D6 add eax, ebp
    c.eax = R32(c.eax);  // 004495D8 mov eax, [eax]
    Push(c, 0xC1165808u);  // 004495DA push 0xC1165808
    Push(c, 0x70B89A4u);  // 004495DF push 0x70B89A4
    Push(c, c.eax);  // 004495E4 push eax
    CallAt(c, R32(0x922710u), 0x004495EB);  // 004495E5 call [0x00922710]
    c.edi = R32(0x921CBCu);  // 004495EB mov edi, [0x00921CBC]
    c.eax = R32(c.edi + 0x888u);  // 004495F1 mov eax, [edi+0x888]
    c.edi = c.edi + 0x880u;  // 004495F7 add edi, 0x880
    c.esp = c.esp + 0x10u;  // 004495FD add esp, 0x10
    if (c.ebx >= c.eax) {  // 00449602 jb 0x00449610
        c.ecx = c.esi + 0x3u;  // 00449604 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 00449607 push ecx
        Push(c, c.esi);  // 00449608 push esi
        c.ecx = c.edi;  // 00449609 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00449610);  // 0044960B call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00449610 mov eax, [edi]
    c.edx = R32(0x921CD0u);  // 00449612 mov edx, [0x00921CD0]
    c.eax = c.eax + c.ebp;  // 00449618 add eax, ebp
    c.eax = R32(c.eax);  // 0044961A mov eax, [eax]
    Push(c, c.edx);  // 0044961C push edx
    Push(c, c.eax);  // 0044961D push eax
    CallAt(c, R32(0x92268Cu), 0x00449624);  // 0044961E call [0x0092268C]
    c.ecx = R32(0x921CBCu);  // 00449624 mov ecx, [0x00921CBC]
    c.eax = R32(c.ecx + 0x888u);  // 0044962A mov eax, [ecx+0x888]
    c.esp = c.esp + 0x8u;  // 00449630 add esp, 0x08
    c.esi = c.esi + 1u;  // 00449633 inc esi
    c.ebx = 0u;  // 00449634 xor ebx, ebx
    c.ebp = c.ebp + 0x4u;  // 00449636 add ebp, 0x04
    c.edx = c.esi - 0x1u;  // 00449639 lea edx, [esi-0x01]
    SetLow8(c.ebx, (int32_t(c.edx) < int32_t(c.eax)) ? 1u : 0u);  // 0044963E setl bl
    c.eax = c.ebx;  // 00449641 mov eax, ebx
    if (c.eax != 0) goto loc_004495B0;  // 00449645 jnz 0x004495B0
loc_0044964B:
    c.esi = R32(c.ecx + 0x4u);  // 0044964B mov esi, [ecx+0x04]
    Push(c, 0xCu);  // 0044964E push 0x0C
    CallAt(c, R32(0x922928u), 0x00449656);  // 00449650 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00449656 add esp, 0x04
    if (c.eax != 0) {  // 0044965B jz 0x0044966F
        W32(c.eax, 0x7F5BA0u);  // 0044965D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x434E40u);  // 00449663 mov dword ptr [eax+0x04], 0x434E40
        W32(c.eax + 0x8u, c.esi);  // 0044966A mov [eax+0x08], esi
        goto loc_00449671;  // 0044966D jmp 0x00449671
    }
    c.eax = 0u;  // 0044966F xor eax, eax
loc_00449671:
    Push(c, 0x0u);  // 00449671 push 0x00
    Push(c, c.eax);  // 00449673 push eax
    Push(c, c.esi);  // 00449674 push esi
    Push(c, 0x0u);  // 00449675 push 0x00
    Push(c, 0x0u);  // 00449677 push 0x00
    Push(c, 0x0u);  // 00449679 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00449681);  // 0044967B call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00449681 add esp, 0x18
    c.edi = 0x4E43DFD6u;  // 00449684 mov edi, 0x4E43DFD6
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 00449689 or ebp, 0xFFFFFFFF
loc_0044968C:
    Push(c, 0x7F62CCu);  // 0044968C push 0x7F62CC
    c.ecx = c.esp + 0x1Cu;  // 00449691 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0044969A);  // 00449695 call 0x0011EB50
    Push(c, 0x0u);  // 0044969A push 0x00
    Push(c, 0x0u);  // 0044969C push 0x00
    Push(c, 0x0u);  // 0044969E push 0x00
    c.eax = c.esp + 0x24u;  // 004496A0 lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 004496A4 push 0xD786B4C
    Push(c, c.eax);  // 004496A9 push eax
    W32(c.esp + 0x4Cu, 0x4u);  // 004496AA mov dword ptr [esp+0x4C], 0x04
    CallAt(c, R32(0x9221C4u), 0x004496B8);  // 004496B2 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004496B8 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 004496BB lea ecx, [esp+0x18]
    c.esi = c.eax;  // 004496BF mov esi, eax
    W32(c.esp + 0x38u, c.ebp);  // 004496C1 mov [esp+0x38], ebp
    CallAt(c, 0x0011D640, 0x004496CA);  // 004496C5 call 0x0011D640
    Push(c, c.esi);  // 004496CA push esi
    CallAt(c, R32(0x922570u), 0x004496D1);  // 004496CB call [0x00922570]
    c.ecx = R32(0x921CBCu);  // 004496D1 mov ecx, [0x00921CBC]
    W8(c.ecx + 0x860u, uint8_t(0x1u));  // 004496D7 mov byte ptr [ecx+0x860], 0x01
    c.eax = R32(0x921CBCu);  // 004496DE mov eax, [0x00921CBC]
    c.esp = c.esp + 0x4u;  // 004496E3 add esp, 0x04
    if (c.eax != 0) {  // 004496E8 jz 0x004496EF
        c.eax = c.eax + 0x4u;  // 004496EA add eax, 0x04
        goto loc_004496F1;  // 004496ED jmp 0x004496F1
    }
    c.eax = 0u;  // 004496EF xor eax, eax
loc_004496F1:
    c.esi = R32(c.eax);  // 004496F1 mov esi, [eax]
    Push(c, 0xCu);  // 004496F3 push 0x0C
    CallAt(c, R32(0x922928u), 0x004496FB);  // 004496F5 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004496FB add esp, 0x04
    if (c.eax != 0) {  // 00449700 jz 0x00449714
        W32(c.eax, 0x7F5BA0u);  // 00449702 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x446D40u);  // 00449708 mov dword ptr [eax+0x04], 0x446D40
        W32(c.eax + 0x8u, c.esi);  // 0044970F mov [eax+0x08], esi
        goto loc_00449716;  // 00449712 jmp 0x00449716
    }
    c.eax = 0u;  // 00449714 xor eax, eax
loc_00449716:
    Push(c, 0x0u);  // 00449716 push 0x00
    Push(c, c.eax);  // 00449718 push eax
    Push(c, c.esi);  // 00449719 push esi
    Push(c, 0x0u);  // 0044971A push 0x00
    Push(c, 0x0u);  // 0044971C push 0x00
    Push(c, 0x0u);  // 0044971E push 0x00
    CallAt(c, R32(0x92216Cu), 0x00449726);  // 00449720 call [0x0092216C]
    c.eax = R32(0x921CBCu);  // 00449726 mov eax, [0x00921CBC]
    c.ecx = R32(c.eax + 0x844u);  // 0044972B mov ecx, [eax+0x844]
    c.esp = c.esp + 0x18u;  // 00449731 add esp, 0x18
    if (c.ecx != c.edi) {  // 00449736 jz 0x004497E4
        Push(c, 0x7F7FB4u);  // 0044973C push 0x7F7FB4
        c.ecx = c.esp + 0x1Cu;  // 00449741 lea ecx, [esp+0x1C]
        CallAt(c, 0x0011EB50, 0x0044974A);  // 00449745 call 0x0011EB50
        c.edx = R32(0x921CBCu);  // 0044974A mov edx, [0x00921CBC]
        Push(c, c.eax);  // 00449750 push eax
        Push(c, c.ecx);  // 00449751 push ecx
        c.ecx = R32(c.edx + 0x840u);  // 00449752 mov ecx, [edx+0x840]
        c.eax = c.esp;  // 00449758 mov eax, esp
        W32(c.esp + 0x24u, c.esp);  // 0044975A mov [esp+0x24], esp
        Push(c, 0x425640u);  // 0044975E push 0x425640
        Push(c, 0x0u);  // 00449763 push 0x00
        Push(c, 0x0u);  // 00449765 push 0x00
        Push(c, 0x0u);  // 00449767 push 0x00
        Push(c, 0x0u);  // 00449769 push 0x00
        W32(c.esp + 0x54u, 0x5u);  // 0044976B mov dword ptr [esp+0x54], 0x05
        W32(c.eax, c.ecx);  // 00449773 mov [eax], ecx
        CallAt(c, 0x0045A7C0, 0x0044977A);  // 00449775 call 0x0045A7C0
        c.esp = c.esp + 0x1Cu;  // 0044977A add esp, 0x1C
        c.ecx = c.esp + 0x18u;  // 0044977D lea ecx, [esp+0x18]
        W32(c.esp + 0x38u, c.ebp);  // 00449781 mov [esp+0x38], ebp
        CallAt(c, 0x0011D640, 0x0044978A);  // 00449785 call 0x0011D640
        Push(c, 0x7F7F9Cu);  // 0044978A push 0x7F7F9C
        c.ecx = c.esp + 0x1Cu;  // 0044978F lea ecx, [esp+0x1C]
        CallAt(c, 0x0011EB50, 0x00449798);  // 00449793 call 0x0011EB50
        Push(c, 0x0u);  // 00449798 push 0x00
        Push(c, 0x0u);  // 0044979A push 0x00
        Push(c, 0x0u);  // 0044979C push 0x00
        c.edx = c.esp + 0x24u;  // 0044979E lea edx, [esp+0x24]
        Push(c, 0xD786B4Cu);  // 004497A2 push 0xD786B4C
        Push(c, c.edx);  // 004497A7 push edx
        W32(c.esp + 0x4Cu, 0x6u);  // 004497A8 mov dword ptr [esp+0x4C], 0x06
        CallAt(c, R32(0x9221C4u), 0x004497B6);  // 004497B0 call [0x009221C4]
        c.esp = c.esp + 0x14u;  // 004497B6 add esp, 0x14
        c.ecx = c.esp + 0x18u;  // 004497B9 lea ecx, [esp+0x18]
        c.esi = c.eax;  // 004497BD mov esi, eax
        W32(c.esp + 0x38u, c.ebp);  // 004497BF mov [esp+0x38], ebp
        CallAt(c, 0x0011D640, 0x004497C8);  // 004497C3 call 0x0011D640
        c.eax = 0xE2A210CFu;  // 004497C8 mov eax, 0xE2A210CF
        Push(c, c.eax);  // 004497CD push eax
        Push(c, c.ecx);  // 004497CE push ecx
        c.eax = c.esp;  // 004497CF mov eax, esp
        W32(c.esp + 0x24u, c.esp);  // 004497D1 mov [esp+0x24], esp
        W32(c.eax, c.esi);  // 004497D5 mov [eax], esi
        CallAt(c, 0x0011E570, 0x004497DC);  // 004497D7 call 0x0011E570
        c.eax = R32(0x921CBCu);  // 004497DC mov eax, [0x00921CBC]
        c.esp = c.esp + 0x8u;  // 004497E1 add esp, 0x08
    }
    if (c.eax != 0) {  // 004497E6 jz 0x004497ED
        c.eax = c.eax + 0x4u;  // 004497E8 add eax, 0x04
        goto loc_004497EF;  // 004497EB jmp 0x004497EF
    }
    c.eax = 0u;  // 004497ED xor eax, eax
loc_004497EF:
    c.esi = R32(c.eax);  // 004497EF mov esi, [eax]
    Push(c, 0xCu);  // 004497F1 push 0x0C
    CallAt(c, R32(0x922928u), 0x004497F9);  // 004497F3 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004497F9 add esp, 0x04
    if (c.eax != 0) {  // 004497FE jz 0x00449812
        W32(c.eax, 0x7F5BA0u);  // 00449800 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4468D0u);  // 00449806 mov dword ptr [eax+0x04], 0x4468D0
        W32(c.eax + 0x8u, c.esi);  // 0044980D mov [eax+0x08], esi
        goto loc_00449814;  // 00449810 jmp 0x00449814
    }
    c.eax = 0u;  // 00449812 xor eax, eax
loc_00449814:
    Push(c, 0x0u);  // 00449814 push 0x00
    Push(c, c.eax);  // 00449816 push eax
    Push(c, c.esi);  // 00449817 push esi
    Push(c, 0x0u);  // 00449818 push 0x00
    Push(c, 0x0u);  // 0044981A push 0x00
    Push(c, 0x0u);  // 0044981C push 0x00
    CallAt(c, R32(0x92216Cu), 0x00449824);  // 0044981E call [0x0092216C]
    c.eax = R32(0x921CBCu);  // 00449824 mov eax, [0x00921CBC]
    c.ecx = R32(c.eax + 0x844u);  // 00449829 mov ecx, [eax+0x844]
    c.esp = c.esp + 0x18u;  // 0044982F add esp, 0x18
    if (c.ecx == c.edi) goto loc_00449B66;  // 00449834 jz 0x00449B66
    LoadSS(c, 0, R32(0x7F4DBCu));  // 0044983A movss xmm0, dword ptr [0x007F4DBC]
    Push(c, c.ecx);  // 00449842 push ecx
    c.ecx = c.esp;  // 00449843 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00449845 mov [esp+0x20], esp
    W32(c.ecx, c.xmm[0].u[0]);  // 00449849 movss [ecx], xmm0
    Push(c, c.ecx);  // 0044984D push ecx
    c.eax = c.eax + 0x4u;  // 0044984E add eax, 0x04
    c.eax = R32(c.eax);  // 00449851 mov eax, [eax]
    c.ecx = c.esp;  // 00449853 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00449855 mov [esp+0x24], esp
    W32(c.ecx, c.eax);  // 00449859 mov [ecx], eax
    CallAt(c, 0x0041BE80, 0x00449860);  // 0044985B call 0x0041BE80
    c.eax = R32(0x921CBCu);  // 00449860 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 00449865 add esp, 0x08
    if (c.eax != 0) {  // 0044986A jz 0x00449871
        c.eax = c.eax + 0x4u;  // 0044986C add eax, 0x04
        goto loc_00449873;  // 0044986F jmp 0x00449873
    }
    c.eax = 0u;  // 00449871 xor eax, eax
loc_00449873:
    c.eax = R32(c.eax);  // 00449873 mov eax, [eax]
    Push(c, 0x91C34BF2u);  // 00449875 push 0x91C34BF2
    Push(c, c.eax);  // 0044987A push eax
    CallAt(c, R32(0x9221A4u), 0x00449881);  // 0044987B call [0x009221A4]
    c.eax = R32(0x921CBCu);  // 00449881 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 00449886 add esp, 0x08
    if (c.eax != 0) {  // 0044988B jz 0x00449892
        c.esi = c.eax + 0x4u;  // 0044988D lea esi, [eax+0x04]
        goto loc_00449894;  // 00449890 jmp 0x00449894
    }
    c.esi = 0u;  // 00449892 xor esi, esi
loc_00449894:
    Push(c, 0x7F7F88u);  // 00449894 push 0x7F7F88
    c.ecx = c.esp + 0x1Cu;  // 00449899 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004498A2);  // 0044989D call 0x0011EB50
    Push(c, c.eax);  // 004498A2 push eax
    Push(c, c.ecx);  // 004498A3 push ecx
    c.ecx = R32(c.esi);  // 004498A4 mov ecx, [esi]
    c.eax = c.esp;  // 004498A6 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004498A8 mov [esp+0x24], esp
    Push(c, 0x13C0D0u);  // 004498AC push 0x13C0D0
    Push(c, 0x0u);  // 004498B1 push 0x00
    Push(c, 0x0u);  // 004498B3 push 0x00
    Push(c, 0x0u);  // 004498B5 push 0x00
    Push(c, 0x0u);  // 004498B7 push 0x00
    W32(c.esp + 0x54u, 0x7u);  // 004498B9 mov dword ptr [esp+0x54], 0x07
    W32(c.eax, c.ecx);  // 004498C1 mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x004498C8);  // 004498C3 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 004498C8 add esp, 0x1C
    c.ecx = c.esp + 0x18u;  // 004498CB lea ecx, [esp+0x18]
    W32(c.esp + 0x38u, c.ebp);  // 004498CF mov [esp+0x38], ebp
    CallAt(c, 0x0011D640, 0x004498D8);  // 004498D3 call 0x0011D640
    c.eax = R32(0x921CBCu);  // 004498D8 mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 004498DF jz 0x004498E6
        c.esi = c.eax + 0x4u;  // 004498E1 lea esi, [eax+0x04]
        goto loc_004498E8;  // 004498E4 jmp 0x004498E8
    }
    c.esi = 0u;  // 004498E6 xor esi, esi
loc_004498E8:
    Push(c, 0x7F7F70u);  // 004498E8 push 0x7F7F70
    c.ecx = c.esp + 0x1Cu;  // 004498ED lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004498F6);  // 004498F1 call 0x0011EB50
    c.edx = R32(c.esi);  // 004498F6 mov edx, [esi]
    Push(c, c.eax);  // 004498F8 push eax
    Push(c, c.ecx);  // 004498F9 push ecx
    c.eax = c.esp;  // 004498FA mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004498FC mov [esp+0x24], esp
    Push(c, 0x13C0D0u);  // 00449900 push 0x13C0D0
    Push(c, 0x0u);  // 00449905 push 0x00
    Push(c, 0x0u);  // 00449907 push 0x00
    Push(c, 0x0u);  // 00449909 push 0x00
    Push(c, 0x0u);  // 0044990B push 0x00
    W32(c.esp + 0x54u, 0x8u);  // 0044990D mov dword ptr [esp+0x54], 0x08
    W32(c.eax, c.edx);  // 00449915 mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x0044991C);  // 00449917 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 0044991C add esp, 0x1C
    c.ecx = c.esp + 0x18u;  // 0044991F lea ecx, [esp+0x18]
    W32(c.esp + 0x38u, c.ebp);  // 00449923 mov [esp+0x38], ebp
    CallAt(c, 0x0011D640, 0x0044992C);  // 00449927 call 0x0011D640
    Push(c, 0x7F7F58u);  // 0044992C push 0x7F7F58
    c.ecx = c.esp + 0x1Cu;  // 00449931 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0044993A);  // 00449935 call 0x0011EB50
    Push(c, 0x0u);  // 0044993A push 0x00
    Push(c, 0x0u);  // 0044993C push 0x00
    Push(c, 0x0u);  // 0044993E push 0x00
    c.eax = c.esp + 0x24u;  // 00449940 lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00449944 push 0xD786B4C
    Push(c, c.eax);  // 00449949 push eax
    W32(c.esp + 0x4Cu, 0x9u);  // 0044994A mov dword ptr [esp+0x4C], 0x09
    CallAt(c, R32(0x9221C4u), 0x00449958);  // 00449952 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00449958 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0044995B lea ecx, [esp+0x18]
    c.esi = c.eax;  // 0044995F mov esi, eax
    W32(c.esp + 0x38u, c.ebp);  // 00449961 mov [esp+0x38], ebp
    CallAt(c, 0x0011D640, 0x0044996A);  // 00449965 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 0044996A mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0044996F push eax
    Push(c, c.ecx);  // 00449970 push ecx
    c.eax = c.esp;  // 00449971 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00449973 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 00449977 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0044997E);  // 00449979 call 0x0011E570
    c.eax = R32(0x921CBCu);  // 0044997E mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 00449983 add esp, 0x08
    if (c.eax != 0) {  // 00449988 jz 0x0044998F
        c.ecx = c.eax + 0x4u;  // 0044998A lea ecx, [eax+0x04]
        goto loc_00449991;  // 0044998D jmp 0x00449991
    }
    c.ecx = 0u;  // 0044998F xor ecx, ecx
loc_00449991:
    LoadSS(c, 0, R32(0x83EEF8u));  // 00449991 movss xmm0, dword ptr [0x0083EEF8]
    Push(c, c.ecx);  // 00449999 push ecx
    c.eax = c.esp;  // 0044999A mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0044999C mov [esp+0x20], esp
    Push(c, c.ecx);  // 004499A0 push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 004499A1 movss [eax], xmm0
    c.ecx = R32(c.ecx);  // 004499A5 mov ecx, [ecx]
    c.eax = c.esp;  // 004499A7 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004499A9 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 004499AD mov [eax], ecx
    CallAt(c, 0x0041BE80, 0x004499B4);  // 004499AF call 0x0041BE80
    c.eax = R32(0x921CBCu);  // 004499B4 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 004499B9 add esp, 0x08
    if (c.eax != 0) {  // 004499BE jz 0x004499C5
        c.esi = c.eax + 0x4u;  // 004499C0 lea esi, [eax+0x04]
        goto loc_004499C7;  // 004499C3 jmp 0x004499C7
    }
    c.esi = 0u;  // 004499C5 xor esi, esi
loc_004499C7:
    Push(c, 0x7F7F40u);  // 004499C7 push 0x7F7F40
    c.ecx = c.esp + 0x20u;  // 004499CC lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x004499D5);  // 004499D0 call 0x0011EB50
    LoadSS(c, 0, R32(0x83ECE8u));  // 004499D5 movss xmm0, dword ptr [0x0083ECE8]
    c.edx = c.esp + 0x18u;  // 004499DD lea edx, [esp+0x18]
    Push(c, c.edx);  // 004499E1 push edx
    c.edx = R32(c.esi);  // 004499E2 mov edx, [esi]
    c.ecx = c.esp + 0x18u;  // 004499E4 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004499E8 push ecx
    Push(c, c.eax);  // 004499E9 push eax
    Push(c, c.ecx);  // 004499EA push ecx
    c.eax = c.esp;  // 004499EB mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004499ED mov [esp+0x30], esp
    Push(c, 0x4309B0u);  // 004499F1 push 0x4309B0
    Push(c, 0x0u);  // 004499F6 push 0x00
    Push(c, 0x0u);  // 004499F8 push 0x00
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 004499FA movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x83EC9Cu));  // 00449A00 movss xmm0, dword ptr [0x0083EC9C]
    Push(c, 0x0u);  // 00449A08 push 0x00
    Push(c, 0x0u);  // 00449A0A push 0x00
    W32(c.esp + 0x5Cu, 0xAu);  // 00449A0C mov dword ptr [esp+0x5C], 0x0A
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00449A14 movss [esp+0x38], xmm0
    W32(c.eax, c.edx);  // 00449A1A mov [eax], edx
    CallAt(c, 0x0045B190, 0x00449A21);  // 00449A1C call 0x0045B190
    c.esp = c.esp + 0x24u;  // 00449A21 add esp, 0x24
    c.ecx = c.esp + 0x1Cu;  // 00449A24 lea ecx, [esp+0x1C]
    W32(c.esp + 0x38u, c.ebp);  // 00449A28 mov [esp+0x38], ebp
    CallAt(c, 0x0011D640, 0x00449A31);  // 00449A2C call 0x0011D640
    c.eax = R32(0x921CBCu);  // 00449A31 mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 00449A38 jz 0x00449A3F
        c.esi = c.eax + 0x4u;  // 00449A3A lea esi, [eax+0x04]
        goto loc_00449A41;  // 00449A3D jmp 0x00449A41
    }
    c.esi = 0u;  // 00449A3F xor esi, esi
loc_00449A41:
    Push(c, 0x7F7F28u);  // 00449A41 push 0x7F7F28
    c.ecx = c.esp + 0x18u;  // 00449A46 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00449A4F);  // 00449A4A call 0x0011EB50
    LoadSS(c, 0, R32(0x83ECE8u));  // 00449A4F movss xmm0, dword ptr [0x0083ECE8]
    c.ecx = c.esp + 0x1Cu;  // 00449A57 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00449A5B push ecx
    c.edx = c.esp + 0x1Cu;  // 00449A5C lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00449A60 push edx
    Push(c, c.eax);  // 00449A61 push eax
    Push(c, c.ecx);  // 00449A62 push ecx
    c.ecx = R32(c.esi);  // 00449A63 mov ecx, [esi]
    c.eax = c.esp;  // 00449A65 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00449A67 mov [esp+0x30], esp
    Push(c, 0x4309B0u);  // 00449A6B push 0x4309B0
    Push(c, 0x0u);  // 00449A70 push 0x00
    Push(c, 0x0u);  // 00449A72 push 0x00
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00449A74 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x83EC9Cu));  // 00449A7A movss xmm0, dword ptr [0x0083EC9C]
    Push(c, 0x0u);  // 00449A82 push 0x00
    Push(c, 0x0u);  // 00449A84 push 0x00
    W32(c.esp + 0x5Cu, 0xBu);  // 00449A86 mov dword ptr [esp+0x5C], 0x0B
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00449A8E movss [esp+0x3C], xmm0
    W32(c.eax, c.ecx);  // 00449A94 mov [eax], ecx
    CallAt(c, 0x0045B190, 0x00449A9B);  // 00449A96 call 0x0045B190
    c.esp = c.esp + 0x24u;  // 00449A9B add esp, 0x24
    c.ecx = c.esp + 0x14u;  // 00449A9E lea ecx, [esp+0x14]
    W32(c.esp + 0x38u, c.ebp);  // 00449AA2 mov [esp+0x38], ebp
    CallAt(c, 0x0011D640, 0x00449AAB);  // 00449AA6 call 0x0011D640
    c.eax = R32(0x921CBCu);  // 00449AAB mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 00449AB2 jz 0x00449AB9
        c.eax = c.eax + 0x4u;  // 00449AB4 add eax, 0x04
        goto loc_00449ABB;  // 00449AB7 jmp 0x00449ABB
    }
    c.eax = 0u;  // 00449AB9 xor eax, eax
loc_00449ABB:
    c.esi = R32(c.eax);  // 00449ABB mov esi, [eax]
    Push(c, 0xCu);  // 00449ABD push 0x0C
    CallAt(c, R32(0x922928u), 0x00449AC5);  // 00449ABF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00449AC5 add esp, 0x04
    if (c.eax != 0) {  // 00449ACA jz 0x00449ADE
        W32(c.eax, 0x7F5BA0u);  // 00449ACC mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x434FB0u);  // 00449AD2 mov dword ptr [eax+0x04], 0x434FB0
        W32(c.eax + 0x8u, c.esi);  // 00449AD9 mov [eax+0x08], esi
        goto loc_00449AE0;  // 00449ADC jmp 0x00449AE0
    }
    c.eax = 0u;  // 00449ADE xor eax, eax
loc_00449AE0:
    Push(c, 0x0u);  // 00449AE0 push 0x00
    Push(c, c.eax);  // 00449AE2 push eax
    Push(c, c.esi);  // 00449AE3 push esi
    Push(c, 0x0u);  // 00449AE4 push 0x00
    Push(c, 0x0u);  // 00449AE6 push 0x00
    Push(c, 0x0u);  // 00449AE8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00449AF0);  // 00449AEA call [0x0092216C]
    c.eax = R32(0x921CBCu);  // 00449AF0 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x18u;  // 00449AF5 add esp, 0x18
    if (c.eax != 0) {  // 00449AFA jz 0x00449B01
        c.eax = c.eax + 0x4u;  // 00449AFC add eax, 0x04
        goto loc_00449B03;  // 00449AFF jmp 0x00449B03
    }
    c.eax = 0u;  // 00449B01 xor eax, eax
loc_00449B03:
    c.esi = R32(c.eax);  // 00449B03 mov esi, [eax]
    Push(c, 0xCu);  // 00449B05 push 0x0C
    CallAt(c, R32(0x922928u), 0x00449B0D);  // 00449B07 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00449B0D add esp, 0x04
    if (c.eax != 0) {  // 00449B12 jz 0x00449B26
        W32(c.eax, 0x7F5BA0u);  // 00449B14 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x443570u);  // 00449B1A mov dword ptr [eax+0x04], 0x443570
        W32(c.eax + 0x8u, c.esi);  // 00449B21 mov [eax+0x08], esi
        goto loc_00449B28;  // 00449B24 jmp 0x00449B28
    }
    c.eax = 0u;  // 00449B26 xor eax, eax
loc_00449B28:
    Push(c, 0x0u);  // 00449B28 push 0x00
    Push(c, c.eax);  // 00449B2A push eax
    Push(c, c.esi);  // 00449B2B push esi
    Push(c, 0x0u);  // 00449B2C push 0x00
    Push(c, 0x0u);  // 00449B2E push 0x00
    Push(c, 0x0u);  // 00449B30 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00449B38);  // 00449B32 call [0x0092216C]
    c.eax = R32(0x921CBCu);  // 00449B38 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x18u;  // 00449B3D add esp, 0x18
    if (c.eax != 0) {  // 00449B42 jz 0x00449B49
        c.eax = c.eax + 0x4u;  // 00449B44 add eax, 0x04
        goto loc_00449B4B;  // 00449B47 jmp 0x00449B4B
    }
    c.eax = 0u;  // 00449B49 xor eax, eax
loc_00449B4B:
    c.edx = R32(c.eax);  // 00449B4B mov edx, [eax]
    c.ecx = 0x8D4BAC3u;  // 00449B4D mov ecx, 0x8D4BAC3
    Push(c, c.ecx);  // 00449B52 push ecx
    Push(c, c.ecx);  // 00449B53 push ecx
    c.ecx = c.esp;  // 00449B54 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 00449B56 mov [esp+0x28], esp
    W32(c.ecx, c.edx);  // 00449B5A mov [ecx], edx
    CallAt(c, 0x0011E570, 0x00449B61);  // 00449B5C call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00449B61 add esp, 0x08
    goto loc_00449B9F;  // 00449B64 jmp 0x00449B9F
loc_00449B66:
    c.esi = R32(c.eax + 0x4u);  // 00449B66 mov esi, [eax+0x04]
    Push(c, 0xCu);  // 00449B69 push 0x0C
    CallAt(c, R32(0x922928u), 0x00449B71);  // 00449B6B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00449B71 add esp, 0x04
    if (c.eax != 0) {  // 00449B76 jz 0x00449B8A
        W32(c.eax, 0x7F5BA0u);  // 00449B78 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x443570u);  // 00449B7E mov dword ptr [eax+0x04], 0x443570
        W32(c.eax + 0x8u, c.esi);  // 00449B85 mov [eax+0x08], esi
        goto loc_00449B8C;  // 00449B88 jmp 0x00449B8C
    }
    c.eax = 0u;  // 00449B8A xor eax, eax
loc_00449B8C:
    Push(c, 0x0u);  // 00449B8C push 0x00
    Push(c, c.eax);  // 00449B8E push eax
    Push(c, c.esi);  // 00449B8F push esi
    Push(c, 0x0u);  // 00449B90 push 0x00
    Push(c, 0x0u);  // 00449B92 push 0x00
    Push(c, 0x0u);  // 00449B94 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00449B9C);  // 00449B96 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00449B9C add esp, 0x18
loc_00449B9F:
    c.eax = R32(0x921CBCu);  // 00449B9F mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 00449BA6 jz 0x00449BAD
        c.eax = c.eax + 0x4u;  // 00449BA8 add eax, 0x04
        goto loc_00449BAF;  // 00449BAB jmp 0x00449BAF
    }
    c.eax = 0u;  // 00449BAD xor eax, eax
loc_00449BAF:
    c.esi = R32(c.eax);  // 00449BAF mov esi, [eax]
    Push(c, 0xCu);  // 00449BB1 push 0x0C
    CallAt(c, R32(0x922928u), 0x00449BB9);  // 00449BB3 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00449BB9 add esp, 0x04
    if (c.eax != 0) {  // 00449BBE jz 0x00449BD2
        W32(c.eax, 0x7F5BA0u);  // 00449BC0 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x434890u);  // 00449BC6 mov dword ptr [eax+0x04], 0x434890
        W32(c.eax + 0x8u, c.esi);  // 00449BCD mov [eax+0x08], esi
        goto loc_00449BD4;  // 00449BD0 jmp 0x00449BD4
    }
    c.eax = 0u;  // 00449BD2 xor eax, eax
loc_00449BD4:
    Push(c, 0x0u);  // 00449BD4 push 0x00
    Push(c, c.eax);  // 00449BD6 push eax
    Push(c, c.esi);  // 00449BD7 push esi
    Push(c, 0x0u);  // 00449BD8 push 0x00
    Push(c, 0x0u);  // 00449BDA push 0x00
    Push(c, 0x0u);  // 00449BDC push 0x00
    CallAt(c, R32(0x92216Cu), 0x00449BE4);  // 00449BDE call [0x0092216C]
    c.eax = R32(0x921CBCu);  // 00449BE4 mov eax, [0x00921CBC]
    c.ecx = R32(c.eax + 0x844u);  // 00449BE9 mov ecx, [eax+0x844]
    c.esp = c.esp + 0x18u;  // 00449BEF add esp, 0x18
    if (c.ecx == c.edi) goto loc_00449C86;  // 00449BF4 jz 0x00449C86
    Push(c, 0x7F7F1Cu);  // 00449BFA push 0x7F7F1C
    c.ecx = c.esp + 0x1Cu;  // 00449BFF lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00449C08);  // 00449C03 call 0x0011EB50
    Push(c, 0x0u);  // 00449C08 push 0x00
    Push(c, 0x0u);  // 00449C0A push 0x00
    Push(c, 0x0u);  // 00449C0C push 0x00
    c.eax = c.esp + 0x24u;  // 00449C0E lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00449C12 push 0xD786B4C
    Push(c, c.eax);  // 00449C17 push eax
    W32(c.esp + 0x4Cu, 0xCu);  // 00449C18 mov dword ptr [esp+0x4C], 0x0C
    CallAt(c, R32(0x9221C4u), 0x00449C26);  // 00449C20 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00449C26 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00449C29 lea ecx, [esp+0x18]
    c.edi = c.eax;  // 00449C2D mov edi, eax
    W32(c.esp + 0x38u, c.ebp);  // 00449C2F mov [esp+0x38], ebp
    CallAt(c, 0x0011D640, 0x00449C38);  // 00449C33 call 0x0011D640
    c.eax = R32(0x921CBCu);  // 00449C38 mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 00449C3F jz 0x00449C46
        c.eax = c.eax + 0x4u;  // 00449C41 add eax, 0x04
        goto loc_00449C48;  // 00449C44 jmp 0x00449C48
    }
    c.eax = 0u;  // 00449C46 xor eax, eax
loc_00449C48:
    c.esi = R32(c.eax);  // 00449C48 mov esi, [eax]
    Push(c, 0xCu);  // 00449C4A push 0x0C
    CallAt(c, R32(0x922928u), 0x00449C52);  // 00449C4C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00449C52 add esp, 0x04
    if (c.eax != 0) {  // 00449C57 jz 0x00449C6B
        W32(c.eax, 0x7F5BA0u);  // 00449C59 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x41A230u);  // 00449C5F mov dword ptr [eax+0x04], 0x41A230
        W32(c.eax + 0x8u, c.esi);  // 00449C66 mov [eax+0x08], esi
        goto loc_00449C6D;  // 00449C69 jmp 0x00449C6D
    }
    c.eax = 0u;  // 00449C6B xor eax, eax
loc_00449C6D:
    Push(c, c.eax);  // 00449C6D push eax
    Push(c, 0xE2A210CFu);  // 00449C6E push 0xE2A210CF
    Push(c, c.edi);  // 00449C73 push edi
    Push(c, c.esi);  // 00449C74 push esi
    Push(c, 0x0u);  // 00449C75 push 0x00
    Push(c, 0x0u);  // 00449C77 push 0x00
    Push(c, 0x0u);  // 00449C79 push 0x00
    CallAt(c, R32(0x922170u), 0x00449C81);  // 00449C7B call [0x00922170]
    c.esp = c.esp + 0x1Cu;  // 00449C81 add esp, 0x1C
    goto loc_00449CBF;  // 00449C84 jmp 0x00449CBF
loc_00449C86:
    c.esi = R32(c.eax + 0x4u);  // 00449C86 mov esi, [eax+0x04]
    Push(c, 0xCu);  // 00449C89 push 0x0C
    CallAt(c, R32(0x922928u), 0x00449C91);  // 00449C8B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00449C91 add esp, 0x04
    if (c.eax != 0) {  // 00449C96 jz 0x00449CAA
        W32(c.eax, 0x7F5BA0u);  // 00449C98 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x41A230u);  // 00449C9E mov dword ptr [eax+0x04], 0x41A230
        W32(c.eax + 0x8u, c.esi);  // 00449CA5 mov [eax+0x08], esi
        goto loc_00449CAC;  // 00449CA8 jmp 0x00449CAC
    }
    c.eax = 0u;  // 00449CAA xor eax, eax
loc_00449CAC:
    Push(c, 0x0u);  // 00449CAC push 0x00
    Push(c, c.eax);  // 00449CAE push eax
    Push(c, c.esi);  // 00449CAF push esi
    Push(c, 0x0u);  // 00449CB0 push 0x00
    Push(c, 0x0u);  // 00449CB2 push 0x00
    Push(c, 0x0u);  // 00449CB4 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00449CBC);  // 00449CB6 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00449CBC add esp, 0x18
loc_00449CBF:
    c.eax = R32(0x921CBCu);  // 00449CBF mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 00449CC6 jz 0x00449CCD
        c.eax = c.eax + 0x4u;  // 00449CC8 add eax, 0x04
        goto loc_00449CCF;  // 00449CCB jmp 0x00449CCF
    }
    c.eax = 0u;  // 00449CCD xor eax, eax
loc_00449CCF:
    c.esi = R32(c.eax);  // 00449CCF mov esi, [eax]
    Push(c, 0xCu);  // 00449CD1 push 0x0C
    CallAt(c, R32(0x922928u), 0x00449CD9);  // 00449CD3 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00449CD9 add esp, 0x04
    if (c.eax != 0) {  // 00449CDE jz 0x00449CF2
        W32(c.eax, 0x7F5BA0u);  // 00449CE0 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x444D50u);  // 00449CE6 mov dword ptr [eax+0x04], 0x444D50
        W32(c.eax + 0x8u, c.esi);  // 00449CED mov [eax+0x08], esi
        goto loc_00449CF4;  // 00449CF0 jmp 0x00449CF4
    }
    c.eax = 0u;  // 00449CF2 xor eax, eax
loc_00449CF4:
    Push(c, 0x0u);  // 00449CF4 push 0x00
    Push(c, c.eax);  // 00449CF6 push eax
    Push(c, c.esi);  // 00449CF7 push esi
    Push(c, 0x0u);  // 00449CF8 push 0x00
    Push(c, 0x0u);  // 00449CFA push 0x00
    Push(c, 0x0u);  // 00449CFC push 0x00
    CallAt(c, R32(0x92216Cu), 0x00449D04);  // 00449CFE call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00449D04 add esp, 0x18
    Push(c, 0x7F7EFCu);  // 00449D07 push 0x7F7EFC
    c.ecx = c.esp + 0x1Cu;  // 00449D0C lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00449D15);  // 00449D10 call 0x0011EB50
    Push(c, 0x0u);  // 00449D15 push 0x00
    Push(c, 0x0u);  // 00449D17 push 0x00
    Push(c, 0x0u);  // 00449D19 push 0x00
    c.ecx = c.esp + 0x24u;  // 00449D1B lea ecx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00449D1F push 0xD786B4C
    Push(c, c.ecx);  // 00449D24 push ecx
    W32(c.esp + 0x4Cu, 0xDu);  // 00449D25 mov dword ptr [esp+0x4C], 0x0D
    CallAt(c, R32(0x9221C4u), 0x00449D33);  // 00449D2D call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00449D33 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00449D36 lea ecx, [esp+0x18]
    c.esi = c.eax;  // 00449D3A mov esi, eax
    W32(c.esp + 0x38u, c.ebp);  // 00449D3C mov [esp+0x38], ebp
    CallAt(c, 0x0011D640, 0x00449D45);  // 00449D40 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 00449D45 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00449D4A push eax
    Push(c, c.ecx);  // 00449D4B push ecx
    c.eax = c.esp;  // 00449D4C mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00449D4E mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 00449D52 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00449D59);  // 00449D54 call 0x0011E570
    c.eax = R32(0x921CBCu);  // 00449D59 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 00449D5E add esp, 0x08
    if (c.eax != 0) {  // 00449D63 jz 0x00449D6A
        c.eax = c.eax + 0x4u;  // 00449D65 add eax, 0x04
        goto loc_00449D6C;  // 00449D68 jmp 0x00449D6C
    }
    c.eax = 0u;  // 00449D6A xor eax, eax
loc_00449D6C:
    c.esi = R32(c.eax);  // 00449D6C mov esi, [eax]
    Push(c, 0xCu);  // 00449D6E push 0x0C
    CallAt(c, R32(0x922928u), 0x00449D76);  // 00449D70 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00449D76 add esp, 0x04
    if (c.eax != 0) {  // 00449D7B jz 0x00449D8F
        W32(c.eax, 0x7F5BA0u);  // 00449D7D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x435A50u);  // 00449D83 mov dword ptr [eax+0x04], 0x435A50
        W32(c.eax + 0x8u, c.esi);  // 00449D8A mov [eax+0x08], esi
        goto loc_00449D91;  // 00449D8D jmp 0x00449D91
    }
    c.eax = 0u;  // 00449D8F xor eax, eax
loc_00449D91:
    Push(c, 0x0u);  // 00449D91 push 0x00
    Push(c, c.eax);  // 00449D93 push eax
    Push(c, c.esi);  // 00449D94 push esi
    Push(c, 0x0u);  // 00449D95 push 0x00
    Push(c, 0x0u);  // 00449D97 push 0x00
    Push(c, 0x0u);  // 00449D99 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00449DA1);  // 00449D9B call [0x0092216C]
    c.eax = R32(0x921CBCu);  // 00449DA1 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x18u;  // 00449DA6 add esp, 0x18
    if (c.eax != 0) {  // 00449DAB jz 0x00449DB2
        c.ecx = c.eax + 0x4u;  // 00449DAD lea ecx, [eax+0x04]
        goto loc_00449DB4;  // 00449DB0 jmp 0x00449DB4
    }
    c.ecx = 0u;  // 00449DB2 xor ecx, ecx
loc_00449DB4:
    LoadSS(c, 0, R32(0x7F4D6Cu));  // 00449DB4 movss xmm0, dword ptr [0x007F4D6C]
    Push(c, c.ecx);  // 00449DBC push ecx
    c.eax = c.esp;  // 00449DBD mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00449DBF mov [esp+0x24], esp
    W32(c.eax, c.xmm[0].u[0]);  // 00449DC3 movss [eax], xmm0
    c.edx = R32(c.ecx);  // 00449DC7 mov edx, [ecx]
    Push(c, c.ecx);  // 00449DC9 push ecx
    c.eax = c.esp;  // 00449DCA mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00449DCC mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 00449DD0 mov [eax], edx
    CallAt(c, 0x0041BE80, 0x00449DD7);  // 00449DD2 call 0x0041BE80
    c.esp = c.esp + 0x8u;  // 00449DD7 add esp, 0x08
    Push(c, 0x7F7EF4u);  // 00449DDA push 0x7F7EF4
    c.ecx = c.esp + 0x1Cu;  // 00449DDF lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00449DE8);  // 00449DE3 call 0x0011EB50
    Push(c, 0x0u);  // 00449DE8 push 0x00
    Push(c, 0x0u);  // 00449DEA push 0x00
    Push(c, 0x0u);  // 00449DEC push 0x00
    c.eax = c.esp + 0x24u;  // 00449DEE lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00449DF2 push 0xD786B4C
    Push(c, c.eax);  // 00449DF7 push eax
    W32(c.esp + 0x4Cu, 0xEu);  // 00449DF8 mov dword ptr [esp+0x4C], 0x0E
    CallAt(c, R32(0x9221C4u), 0x00449E06);  // 00449E00 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00449E06 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00449E09 lea ecx, [esp+0x18]
    c.esi = c.eax;  // 00449E0D mov esi, eax
    W32(c.esp + 0x38u, c.ebp);  // 00449E0F mov [esp+0x38], ebp
    CallAt(c, 0x0011D640, 0x00449E18);  // 00449E13 call 0x0011D640
    Push(c, c.esi);  // 00449E18 push esi
    CallAt(c, R32(0x922540u), 0x00449E1F);  // 00449E19 call [0x00922540]
    c.eax = R32(0x921CBCu);  // 00449E1F mov eax, [0x00921CBC]
    c.esp = c.esp + 0x4u;  // 00449E24 add esp, 0x04
    if (c.eax != 0) {  // 00449E29 jz 0x00449E30
        c.ecx = c.eax + 0x4u;  // 00449E2B lea ecx, [eax+0x04]
        goto loc_00449E32;  // 00449E2E jmp 0x00449E32
    }
    c.ecx = 0u;  // 00449E30 xor ecx, ecx
loc_00449E32:
    Push(c, c.ecx);  // 00449E32 push ecx
    c.ecx = R32(c.ecx);  // 00449E33 mov ecx, [ecx]
    c.eax = c.esp;  // 00449E35 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00449E37 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 00449E3B mov [eax], ecx
    CallAt(c, 0x00436120, 0x00449E42);  // 00449E3D call 0x00436120
    c.edx = R32(0x921CBCu);  // 00449E42 mov edx, [0x00921CBC]
    c.eax = R32(c.edx + 0x840u);  // 00449E48 mov eax, [edx+0x840]
    Push(c, 0x42000000u);  // 00449E4E push 0x42000000
    Push(c, c.eax);  // 00449E53 push eax
    CallAt(c, R32(0x922DF4u), 0x00449E5A);  // 00449E54 call [0x00922DF4]
    c.esp = c.esp + 0xCu;  // 00449E5A add esp, 0x0C
    Push(c, 0x82DDA8u);  // 00449E5D push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00449E62 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00449E6B);  // 00449E66 call 0x0011EB50
    c.ebx = 0xFu;  // 00449E6B mov ebx, 0x0F
    Push(c, 0x7F7EE4u);  // 00449E70 push 0x7F7EE4
    c.ecx = c.esp + 0x1Cu;  // 00449E75 lea ecx, [esp+0x1C]
    W32(c.esp + 0x3Cu, c.ebx);  // 00449E79 mov [esp+0x3C], ebx
    CallAt(c, 0x0011EB50, 0x00449E82);  // 00449E7D call 0x0011EB50
    Push(c, 0x0u);  // 00449E82 push 0x00
    Push(c, 0x0u);  // 00449E84 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00449E86 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00449E8A push ecx
    c.edx = c.esp + 0x24u;  // 00449E8B lea edx, [esp+0x24]
    Push(c, c.edx);  // 00449E8F push edx
    W8(c.esp + 0x48u, uint8_t(0x10u));  // 00449E90 mov byte ptr [esp+0x48], 0x10
    CallAt(c, R32(0x9221CCu), 0x00449E9B);  // 00449E95 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00449E9B add esp, 0x10
    if (c.eax == c.ebp) {  // 00449EA0 jnz 0x00449EA4
        c.eax = 0u;  // 00449EA2 xor eax, eax
    }
    c.ecx = c.esp + 0x18u;  // 00449EA4 lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.eax);  // 00449EA8 mov [esp+0x10], eax
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 00449EAC mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x00449EB5);  // 00449EB0 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00449EB5 lea ecx, [esp+0x14]
    W32(c.esp + 0x38u, c.ebp);  // 00449EB9 mov [esp+0x38], ebp
    CallAt(c, 0x0011D640, 0x00449EC2);  // 00449EBD call 0x0011D640
    c.ecx = R32(0x921CD0u);  // 00449EC2 mov ecx, [0x00921CD0]
    c.eax = c.esp + 0x10u;  // 00449EC8 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00449ECC push eax
    Push(c, c.ecx);  // 00449ECD push ecx
    CallAt(c, R32(0x922618u), 0x00449ED4);  // 00449ECE call [0x00922618]
    c.eax = R32(0x921CBCu);  // 00449ED4 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 00449ED9 add esp, 0x08
    if (c.eax != 0) {  // 00449EDE jz 0x00449EE5
        c.ecx = c.eax + 0x4u;  // 00449EE0 lea ecx, [eax+0x04]
        goto loc_00449EE7;  // 00449EE3 jmp 0x00449EE7
    }
    c.ecx = 0u;  // 00449EE5 xor ecx, ecx
loc_00449EE7:
    LoadSS(c, 0, R32(0x83EC78u));  // 00449EE7 movss xmm0, dword ptr [0x0083EC78]
    Push(c, c.ecx);  // 00449EEF push ecx
    c.eax = c.esp;  // 00449EF0 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00449EF2 mov [esp+0x24], esp
    W32(c.eax, c.xmm[0].u[0]);  // 00449EF6 movss [eax], xmm0
    c.edx = R32(c.ecx);  // 00449EFA mov edx, [ecx]
    Push(c, c.ecx);  // 00449EFC push ecx
    c.eax = c.esp;  // 00449EFD mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00449EFF mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 00449F03 mov [eax], edx
    CallAt(c, 0x0041BE80, 0x00449F0A);  // 00449F05 call 0x0041BE80
    Push(c, 0x40800000u);  // 00449F0A push 0x40800000
    CallAt(c, 0x0011E4F0, 0x00449F14);  // 00449F0F call 0x0011E4F0
    c.eax = R32(0x921CBCu);  // 00449F14 mov eax, [0x00921CBC]
    c.esp = c.esp + 0xCu;  // 00449F19 add esp, 0x0C
    if (c.eax != 0) {  // 00449F1E jz 0x00449F25
        c.eax = c.eax + 0x4u;  // 00449F20 add eax, 0x04
        goto loc_00449F27;  // 00449F23 jmp 0x00449F27
    }
    c.eax = 0u;  // 00449F25 xor eax, eax
loc_00449F27:
    c.esi = R32(c.eax);  // 00449F27 mov esi, [eax]
    Push(c, 0xCu);  // 00449F29 push 0x0C
    CallAt(c, R32(0x922928u), 0x00449F31);  // 00449F2B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00449F31 add esp, 0x04
    if (c.eax != 0) {  // 00449F36 jz 0x00449F4A
        W32(c.eax, 0x7F5BA0u);  // 00449F38 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x448FB0u);  // 00449F3E mov dword ptr [eax+0x04], 0x448FB0
        W32(c.eax + 0x8u, c.esi);  // 00449F45 mov [eax+0x08], esi
        goto loc_00449F4C;  // 00449F48 jmp 0x00449F4C
    }
    c.eax = 0u;  // 00449F4A xor eax, eax
loc_00449F4C:
    Push(c, 0x0u);  // 00449F4C push 0x00
    Push(c, c.eax);  // 00449F4E push eax
    Push(c, c.esi);  // 00449F4F push esi
    Push(c, 0x0u);  // 00449F50 push 0x00
    Push(c, 0x0u);  // 00449F52 push 0x00
    Push(c, 0x0u);  // 00449F54 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00449F5C);  // 00449F56 call [0x0092216C]
    c.ecx = R32(c.esp + 0x48u);  // 00449F5C mov ecx, [esp+0x48]
    c.esp = c.esp + 0x18u;  // 00449F60 add esp, 0x18
    c.edi = Pop(c);  // 00449F63 pop edi
    c.esi = Pop(c);  // 00449F64 pop esi
    c.ebp = Pop(c);  // 00449F65 pop ebp
    W32(c.fs_base, c.ecx);  // 00449F66 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00449F6D pop ebx
    c.esp = c.esp + 0x2Cu;  // 00449F6E add esp, 0x2C
    return Ret(c);  // 00449F71 ret
}

// BroLvl_prologue_Event1Flow_WaitTillLoop_44B7C9 (0044B7C9): a piece of BroLvl_prologue_Event1Flow (+0x509); the texts target, jl929, event1_sherman, event1_aa_1, event1_panzer1, event1_panzer1_allies, targetname, event1_ai_spot, event1_stuka4_path, event1_dozer_blade, Stuka_FlyBy_2, event2_stuka3_path, PRO_E02LAA_ALL_Stuka, event2_chain3, event2_sherman1_targets, event4_destroy_sherman1, Stuka_FlyBy_1, event4_core_plane_path1; calls DynArray_ReserveIntNeg1_PROLOGUE, ScrNative_HasFlag80044F23, ScrVehNodeField_crash_path_target, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, Scr_WaitTill, ScriptString_FromText, ScrHandle_GetString2AE0, ScriptString_Release, ScriptString_Equals, ScrHandle_GetString2B10, Scr_HashScriptString, ScrValue_InitFromArg, Anim_GetFloat_807116C4, BroLvl_prologue_WaitTill_420BC0, ScrField_drive_state_PROLOGUE, ScrField_tank_firing_PROLOGUE, BroLvl_prologue_StartListThread43D4F0, Call16FC30_Args_171920, Scr_CallImport221C4, ScrVec_Call22B20, Scr_AddThreadImport, Scr_GetArgStrings, ScrArray_AppendEntityList, BroLvl_prologue_DynArray_At_Resize, ScrObj_SetHandle_D14, ScrObj_SetHandle_D24, ScrObj_SetHandle_D0C, ScrObj_SetHandle_DF4, BroLvl_prologue_DynArrayInt0_At, Scr_Free, Scr_StartThread_ent_b_PROLOGUE, Scr_StartThread_ent_b_str_PROLOGUE, ScrVec_Call22B94, BroLvl_prologue_SpawnVehicleDrone, BroScr_Exploder, Scr_StartThread_ent_str_f_PROLOGUE, Scr_StartThread_ent_i_f_f_i_i_i_PROLOGUE, Scr_Wait, ScrIface_Call1CC, BroLvl_prologue_DynArray_CopyCtor, BroLvl_prologue_AddToKeyArray, Scr_StartThread_ent_f_f_PROLOGUE, Scr_StartThread_ent_ent_vec_vec_vec_vec_PROLOGUE, BroLvl_prologue_FriendlyChainThink, Scr_StartThread_ent_ent_PROLOGUE, ScrHandle_GetString2AE8; the script interface's 0x922888, 0x922210, 0x922214, 0x922890, 0x9221D0, 0x9221A4, 0x922894, 0x922B20, 0x922428, 0x922B90, 0x922558, 0x92221C, 0x922688, 0x9227AC, 0x922618, 0x9228D0, 0x922928, 0x92297C, 0x922884, 0x922170; a loop
void BroLvl_prologue_Event1Flow_WaitTillLoop_44B7C9(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp;  // 0044B7C9 lea esp, [esp]
loc_0044B7D0:
    c.ebx = R32(c.esp + 0x1Cu);  // 0044B7D0 mov ebx, [esp+0x1C]
    if (c.ebx >= R32(c.esp + 0x2Cu)) {  // 0044B7D8 jb 0x0044B7EB
        c.eax = c.ebx + 0x4u;  // 0044B7DA lea eax, [ebx+0x04]
        Push(c, c.eax);  // 0044B7DD push eax
        c.ecx = c.ebx + 0x1u;  // 0044B7DE lea ecx, [ebx+0x01]
        Push(c, c.ecx);  // 0044B7E1 push ecx
        c.ecx = c.esp + 0x2Cu;  // 0044B7E2 lea ecx, [esp+0x2C]
        CallAt(c, 0x0045C4A0, 0x0044B7EB);  // 0044B7E6 call 0x0045C4A0
    }
    c.edx = R32(c.esp + 0x24u);  // 0044B7EB mov edx, [esp+0x24]
    c.eax = R32(c.edx + c.ebx * 4);  // 0044B7EF mov eax, [edx+ebx*4]
    c.ebp = c.edx + c.ebx * 4;  // 0044B7F2 lea ebp, [edx+ebx*4]
    Push(c, c.eax);  // 0044B7F5 push eax
    c.ecx = c.esp + 0x7Fu;  // 0044B7F6 lea ecx, [esp+0x7F]
    Push(c, c.ecx);  // 0044B7FA push ecx
    CallAt(c, 0x00198F00, 0x0044B800);  // 0044B7FB call 0x00198F00
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0044B800 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0044B802 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_0044B8D2;  // 0044B807 jz 0x0044B8D2
    if (c.ebx >= R32(c.esp + 0x2Cu)) {  // 0044B811 jb 0x0044B82B
        c.edx = c.ebx + 0x4u;  // 0044B813 lea edx, [ebx+0x04]
        Push(c, c.edx);  // 0044B816 push edx
        c.eax = c.ebx + 0x1u;  // 0044B817 lea eax, [ebx+0x01]
        Push(c, c.eax);  // 0044B81A push eax
        c.ecx = c.esp + 0x2Cu;  // 0044B81B lea ecx, [esp+0x2C]
        CallAt(c, 0x0045C4A0, 0x0044B824);  // 0044B81F call 0x0045C4A0
        c.ecx = R32(c.esp + 0x24u);  // 0044B824 mov ecx, [esp+0x24]
        c.ebp = c.ecx + c.ebx * 4;  // 0044B828 lea ebp, [ecx+ebx*4]
    }
    c.edx = R32(c.ebp);  // 0044B82B mov edx, [ebp]
    Push(c, c.edx);  // 0044B82E push edx
    c.eax = c.esp + 0x158u;  // 0044B82F lea eax, [esp+0x158]
    Push(c, c.eax);  // 0044B836 push eax
    CallAt(c, 0x0018B8A0, 0x0044B83C);  // 0044B837 call 0x0018B8A0
    c.eax = R32(c.eax);  // 0044B83C mov eax, [eax]
    c.esp = c.esp + 0x8u;  // 0044B83E add esp, 0x08
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x64u, c.eax);  // 0044B844 mov [esp+0x64], eax
    if (ua == ub) goto loc_0044B8D2;  // 0044B848 jz 0x0044B8D2
    if (c.ebx >= R32(c.esp + 0x2Cu)) {  // 0044B852 jb 0x0044B86C
        c.ecx = c.ebx + 0x4u;  // 0044B854 lea ecx, [ebx+0x04]
        Push(c, c.ecx);  // 0044B857 push ecx
        c.edx = c.ebx + 0x1u;  // 0044B858 lea edx, [ebx+0x01]
        Push(c, c.edx);  // 0044B85B push edx
        c.ecx = c.esp + 0x2Cu;  // 0044B85C lea ecx, [esp+0x2C]
        CallAt(c, 0x0045C4A0, 0x0044B865);  // 0044B860 call 0x0045C4A0
        c.eax = R32(c.esp + 0x24u);  // 0044B865 mov eax, [esp+0x24]
        c.ebp = c.eax + c.ebx * 4;  // 0044B869 lea ebp, [eax+ebx*4]
    }
    Push(c, c.ebp);  // 0044B86C push ebp
    Push(c, c.edi);  // 0044B86D push edi
    CallAt(c, R32(0x922888u), 0x0044B874);  // 0044B86E call [0x00922888]
    Push(c, c.edi);  // 0044B874 push edi
    CallAt(c, 0x0011DB20, 0x0044B87A);  // 0044B875 call 0x0011DB20
    c.esi = c.eax;  // 0044B87A mov esi, eax
    c.esp = c.esp + 0xCu;  // 0044B87C add esp, 0x0C
    if (c.esi == 0) {  // 0044B881 jnz 0x0044B888
        c.esi = 0x922E94u;  // 0044B883 mov esi, 0x922E94
    }
    Push(c, 0x434381BDu);  // 0044B888 push 0x434381BD
    c.ecx = c.esi;  // 0044B88D mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0044B894);  // 0044B88F call 0x0011DB70
    if (c.eax == 0) {  // 0044B896 jnz 0x0044B8A6
        Push(c, 0xFFFFFFFFu);  // 0044B898 push 0xFFFFFFFF
        Push(c, 0x434381BDu);  // 0044B89A push 0x434381BD
        c.ecx = c.esi;  // 0044B89F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0044B8A6);  // 0044B8A1 call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x64u);  // 0044B8A6 mov ecx, [esp+0x64]
    W32(c.eax, c.ecx);  // 0044B8AA mov [eax], ecx
    c.eax = 0x1EAC1477u;  // 0044B8AC mov eax, 0x1EAC1477
    Push(c, c.eax);  // 0044B8B1 push eax
    Push(c, c.ecx);  // 0044B8B2 push ecx
    c.eax = c.esp;  // 0044B8B3 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0044B8B5 mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 0044B8B9 mov [eax], edi
    CallAt(c, 0x0011E570, 0x0044B8C0);  // 0044B8BB call 0x0011E570
    Push(c, c.edi);  // 0044B8C0 push edi
    CallAt(c, R32(0x922210u), 0x0044B8C7);  // 0044B8C1 call [0x00922210]
    c.esp = c.esp + 0xCu;  // 0044B8C7 add esp, 0x0C
    if (c.eax == 0) goto loc_0044CE64;  // 0044B8CC jz 0x0044CE64
loc_0044B8D2:
    Push(c, c.edi);  // 0044B8D2 push edi
    CallAt(c, R32(0x922214u), 0x0044B8D9);  // 0044B8D3 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0044B8D9 add esp, 0x04
    if (c.eax == 0) goto loc_0044BB39;  // 0044B8DE jz 0x0044BB39
    Push(c, c.edi);  // 0044B8E4 push edi
    CallAt(c, 0x0011DB20, 0x0044B8EA);  // 0044B8E5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0044B8EA add esp, 0x04
    if (c.eax == 0) goto loc_0044BB39;  // 0044B8EF jz 0x0044BB39
    Push(c, 0x714CEA67u);  // 0044B8F5 push 0x714CEA67
    c.ecx = c.eax;  // 0044B8FA mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0044B901);  // 0044B8FC call 0x0011DB70
    if (c.eax != 0) {  // 0044B903 jz 0x0044B909
        c.eax = R32(c.eax);  // 0044B905 mov eax, [eax]
        goto loc_0044B90C;  // 0044B907 jmp 0x0044B90C
    }
    c.eax = c.eax | 0xFFFFFFFFu;  // 0044B909 or eax, 0xFFFFFFFF
loc_0044B90C:
    SetLow8(c.edx, (c.eax != 0xFFFFFFFFu) ? 1u : 0u);  // 0044B90F setnz dl
    c.eax = (c.edx & 0xFF);  // 0044B912 movzx eax, dl
    SetLow8(c.eax, (c.eax != 0) ? 1u : 0u);  // 0044B917 setnz al
    if ((c.eax & 0xFF) == 0) goto loc_0044BB39;  // 0044B91C jz 0x0044BB39
    Push(c, c.edi);  // 0044B922 push edi
    CallAt(c, 0x0011DB20, 0x0044B928);  // 0044B923 call 0x0011DB20
    c.esi = c.eax;  // 0044B928 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0044B92A add esp, 0x04
    if (c.esi == 0) {  // 0044B92F jnz 0x0044B936
        c.esi = 0x922E94u;  // 0044B931 mov esi, 0x922E94
    }
    Push(c, 0x714CEA67u);  // 0044B936 push 0x714CEA67
    c.ecx = c.esi;  // 0044B93B mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0044B942);  // 0044B93D call 0x0011DB70
    c.ebx = c.eax;  // 0044B942 mov ebx, eax
    if (c.ebx == 0) {  // 0044B946 jnz 0x0044B958
        Push(c, 0xFFFFFFFFu);  // 0044B948 push 0xFFFFFFFF
        Push(c, 0x714CEA67u);  // 0044B94A push 0x714CEA67
        c.ecx = c.esi;  // 0044B94F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0044B956);  // 0044B951 call 0x0011EA10
        c.ebx = c.eax;  // 0044B956 mov ebx, eax
    }
    c.esi = R32(c.esp + 0x1Cu);  // 0044B958 mov esi, [esp+0x1C]
    if (c.esi >= R32(c.esp + 0x2Cu)) {  // 0044B960 jb 0x0044B97A
        c.eax = c.esi + 0x4u;  // 0044B962 lea eax, [esi+0x04]
        Push(c, c.eax);  // 0044B965 push eax
        c.ecx = c.esi + 0x1u;  // 0044B966 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 0044B969 push ecx
        c.ecx = c.esp + 0x2Cu;  // 0044B96A lea ecx, [esp+0x2C]
        CallAt(c, 0x0045C4A0, 0x0044B973);  // 0044B96E call 0x0045C4A0
        c.edx = R32(c.esp + 0x24u);  // 0044B973 mov edx, [esp+0x24]
        c.ebp = c.edx + c.esi * 4;  // 0044B977 lea ebp, [edx+esi*4]
    }
    c.eax = R32(c.ebp);  // 0044B97A mov eax, [ebp]
    if (c.eax != R32(c.ebx)) goto loc_0044CE11;  // 0044B97F jnz 0x0044CE11
    Push(c, 0x461C4000u);  // 0044B985 push 0x461C4000
    Push(c, 0x42C80000u);  // 0044B98A push 0x42C80000
    Push(c, c.edi);  // 0044B98F push edi
    CallAt(c, R32(0x922890u), 0x0044B996);  // 0044B990 call [0x00922890]
    c.esp = c.esp + 0xCu;  // 0044B996 add esp, 0x0C
    Push(c, 0x833AD0u);  // 0044B999 push 0x833AD0
    c.ecx = c.esp + 0x3Cu;  // 0044B99E lea ecx, [esp+0x3C]
    CallAt(c, 0x0011EB50, 0x0044B9A7);  // 0044B9A2 call 0x0011EB50
    c.eax = c.esp + 0x10Cu;  // 0044B9A7 lea eax, [esp+0x10C]
    Push(c, c.eax);  // 0044B9AE push eax
    Push(c, c.edi);  // 0044B9AF push edi
    W8(c.esp + 0x1A4u, uint8_t(0xCu));  // 0044B9B0 mov byte ptr [esp+0x1A4], 0x0C
    CallAt(c, 0x0011DB20, 0x0044B9BD);  // 0044B9B8 call 0x0011DB20
    c.esi = c.eax;  // 0044B9BD mov esi, eax
    c.esp = c.esp + 0x4u;  // 0044B9BF add esp, 0x04
    if (c.esi == 0) {  // 0044B9C4 jnz 0x0044B9CB
        c.esi = 0x922E94u;  // 0044B9C6 mov esi, 0x922E94
    }
    Push(c, 0x714CEA67u);  // 0044B9CB push 0x714CEA67
    c.ecx = c.esi;  // 0044B9D0 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0044B9D7);  // 0044B9D2 call 0x0011DB70
    if (c.eax == 0) {  // 0044B9D9 jnz 0x0044B9E9
        Push(c, 0xFFFFFFFFu);  // 0044B9DB push 0xFFFFFFFF
        Push(c, 0x714CEA67u);  // 0044B9DD push 0x714CEA67
        c.ecx = c.esi;  // 0044B9E2 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0044B9E9);  // 0044B9E4 call 0x0011EA10
    }
    c.ecx = c.eax;  // 0044B9E9 mov ecx, eax
    CallAt(c, 0x00119B70, 0x0044B9F0);  // 0044B9EB call 0x00119B70
    Push(c, 0x0u);  // 0044B9F0 push 0x00
    Push(c, 0x0u);  // 0044B9F2 push 0x00
    c.ecx = c.esp + 0x40u;  // 0044B9F4 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 0044B9F8 push ecx
    Push(c, c.eax);  // 0044B9F9 push eax
    W8(c.esp + 0x1ACu, uint8_t(0xDu));  // 0044B9FA mov byte ptr [esp+0x1AC], 0x0D
    CallAt(c, R32(0x9221D0u), 0x0044BA08);  // 0044BA02 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 0044BA08 add esp, 0x10
    c.ecx = c.esp + 0x10Cu;  // 0044BA0B lea ecx, [esp+0x10C]
    W32(c.esp + 0xA4u, c.eax);  // 0044BA12 mov [esp+0xA4], eax
    W8(c.esp + 0x19Cu, uint8_t(0xCu));  // 0044BA19 mov byte ptr [esp+0x19C], 0x0C
    CallAt(c, 0x0011D640, 0x0044BA26);  // 0044BA21 call 0x0011D640
    c.ecx = c.esp + 0x38u;  // 0044BA26 lea ecx, [esp+0x38]
    W8(c.esp + 0x19Cu, uint8_t(0x7u));  // 0044BA2A mov byte ptr [esp+0x19C], 0x07
    CallAt(c, 0x0011D640, 0x0044BA37);  // 0044BA32 call 0x0011D640
    c.edx = c.esp + 0xA4u;  // 0044BA37 lea edx, [esp+0xA4]
    Push(c, c.edx);  // 0044BA3E push edx
    Push(c, c.edi);  // 0044BA3F push edi
    CallAt(c, R32(0x922888u), 0x0044BA46);  // 0044BA40 call [0x00922888]
    c.esp = c.esp + 0x8u;  // 0044BA46 add esp, 0x08
    c.eax = 0x1EAC1477u;  // 0044BA49 mov eax, 0x1EAC1477
    Push(c, c.eax);  // 0044BA4E push eax
    Push(c, c.ecx);  // 0044BA4F push ecx
    c.eax = c.esp;  // 0044BA50 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0044BA52 mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 0044BA56 mov [eax], edi
    CallAt(c, 0x0011E570, 0x0044BA5D);  // 0044BA58 call 0x0011E570
    Push(c, 0x7145B8B5u);  // 0044BA5D push 0x7145B8B5
    Push(c, c.edi);  // 0044BA62 push edi
    CallAt(c, R32(0x9221A4u), 0x0044BA69);  // 0044BA63 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 0044BA69 add esp, 0x10
    c.eax = c.esp + 0xCCu;  // 0044BA6C lea eax, [esp+0xCC]
    Push(c, c.eax);  // 0044BA73 push eax
    Push(c, c.edi);  // 0044BA74 push edi
    CallAt(c, 0x0011DB20, 0x0044BA7A);  // 0044BA75 call 0x0011DB20
    c.esi = c.eax;  // 0044BA7A mov esi, eax
    c.esp = c.esp + 0x4u;  // 0044BA7C add esp, 0x04
    if (c.esi == 0) {  // 0044BA81 jnz 0x0044BA88
        c.esi = 0x922E94u;  // 0044BA83 mov esi, 0x922E94
    }
    Push(c, 0x714CEA67u);  // 0044BA88 push 0x714CEA67
    c.ecx = c.esi;  // 0044BA8D mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0044BA94);  // 0044BA8F call 0x0011DB70
    if (c.eax == 0) {  // 0044BA96 jnz 0x0044BAA6
        Push(c, 0xFFFFFFFFu);  // 0044BA98 push 0xFFFFFFFF
        Push(c, 0x714CEA67u);  // 0044BA9A push 0x714CEA67
        c.ecx = c.esi;  // 0044BA9F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0044BAA6);  // 0044BAA1 call 0x0011EA10
    }
    c.ecx = c.eax;  // 0044BAA6 mov ecx, eax
    CallAt(c, 0x00119B70, 0x0044BAAD);  // 0044BAA8 call 0x00119B70
    Push(c, 0x7F81B8u);  // 0044BAAD push 0x7F81B8
    Push(c, c.eax);  // 0044BAB2 push eax
    W8(c.esp + 0x1A4u, uint8_t(0xEu));  // 0044BAB3 mov byte ptr [esp+0x1A4], 0x0E
    CallAt(c, 0x0011D7C0, 0x0044BAC0);  // 0044BABB call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0044BAC0 add esp, 0x08
    c.ecx = c.esp + 0xCCu;  // 0044BAC3 lea ecx, [esp+0xCC]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0044BACA mov bl, al
    W8(c.esp + 0x19Cu, uint8_t(0x7u));  // 0044BACC mov byte ptr [esp+0x19C], 0x07
    CallAt(c, 0x0011D640, 0x0044BAD9);  // 0044BAD4 call 0x0011D640
    ua = (c.ebx & 0xFF);
    Push(c, 0x49742400u);  // 0044BADB push 0x49742400
    if (ua != 0) {  // 0044BAE0 jz 0x0044BAF3
        Push(c, 0x41200000u);  // 0044BAE2 push 0x41200000
        Push(c, c.edi);  // 0044BAE7 push edi
        CallAt(c, R32(0x922890u), 0x0044BAEE);  // 0044BAE8 call [0x00922890]
        c.esp = c.esp + 0xCu;  // 0044BAEE add esp, 0x0C
        goto loc_0044BAFD;  // 0044BAF1 jmp 0x0044BAFD
    }
    Push(c, c.edi);  // 0044BAF3 push edi
    CallAt(c, R32(0x922894u), 0x0044BAFA);  // 0044BAF4 call [0x00922894]
    c.esp = c.esp + 0x8u;  // 0044BAFA add esp, 0x08
loc_0044BAFD:
    Push(c, c.edi);  // 0044BAFD push edi
    CallAt(c, 0x0011DB20, 0x0044BB03);  // 0044BAFE call 0x0011DB20
    c.esi = c.eax;  // 0044BB03 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0044BB05 add esp, 0x04
    if (c.esi == 0) {  // 0044BB0A jnz 0x0044BB11
        c.esi = 0x922E94u;  // 0044BB0C mov esi, 0x922E94
    }
    Push(c, 0x714CEA67u);  // 0044BB11 push 0x714CEA67
    c.ecx = c.esi;  // 0044BB16 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0044BB1D);  // 0044BB18 call 0x0011DB70
    if (c.eax == 0) {  // 0044BB1F jnz 0x0044BB2F
        Push(c, 0xFFFFFFFFu);  // 0044BB21 push 0xFFFFFFFF
        Push(c, 0x714CEA67u);  // 0044BB23 push 0x714CEA67
        c.ecx = c.esi;  // 0044BB28 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0044BB2F);  // 0044BB2A call 0x0011EA10
    }
    c.ebx = R32(c.esp + 0x1Cu);  // 0044BB2F mov ebx, [esp+0x1C]
    W32(c.eax, 0xFFFFFFFFu);  // 0044BB33 mov dword ptr [eax], 0xFFFFFFFF
loc_0044BB39:
    if (c.ebx >= R32(c.esp + 0x2Cu)) {  // 0044BB3D jb 0x0044BB57
        c.ecx = c.ebx + 0x4u;  // 0044BB3F lea ecx, [ebx+0x04]
        Push(c, c.ecx);  // 0044BB42 push ecx
        c.edx = c.ebx + 0x1u;  // 0044BB43 lea edx, [ebx+0x01]
        Push(c, c.edx);  // 0044BB46 push edx
        c.ecx = c.esp + 0x2Cu;  // 0044BB47 lea ecx, [esp+0x2C]
        CallAt(c, 0x0045C4A0, 0x0044BB50);  // 0044BB4B call 0x0045C4A0
        c.eax = R32(c.esp + 0x24u);  // 0044BB50 mov eax, [esp+0x24]
        c.ebp = c.eax + c.ebx * 4;  // 0044BB54 lea ebp, [eax+ebx*4]
    }
    c.ecx = c.esp + 0xE4u;  // 0044BB57 lea ecx, [esp+0xE4]
    Push(c, c.ecx);  // 0044BB5E push ecx
    c.ecx = c.ebp;  // 0044BB5F mov ecx, ebp
    CallAt(c, 0x00119C90, 0x0044BB66);  // 0044BB61 call 0x00119C90
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0xE4u;  // 0044BB69 lea ecx, [esp+0xE4]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 0044BB70 setnz bl
    CallAt(c, 0x0011D640, 0x0044BB78);  // 0044BB73 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0044CE11;  // 0044BB7A jz 0x0044CE11
    c.ebx = R32(c.esp + 0x1Cu);  // 0044BB80 mov ebx, [esp+0x1C]
    if (c.ebx >= R32(c.esp + 0x2Cu)) {  // 0044BB88 jb 0x0044BBA2
        c.edx = c.ebx + 0x4u;  // 0044BB8A lea edx, [ebx+0x04]
        Push(c, c.edx);  // 0044BB8D push edx
        c.eax = c.ebx + 0x1u;  // 0044BB8E lea eax, [ebx+0x01]
        Push(c, c.eax);  // 0044BB91 push eax
        c.ecx = c.esp + 0x2Cu;  // 0044BB92 lea ecx, [esp+0x2C]
        CallAt(c, 0x0045C4A0, 0x0044BB9B);  // 0044BB96 call 0x0045C4A0
        c.ecx = R32(c.esp + 0x24u);  // 0044BB9B mov ecx, [esp+0x24]
        c.ebp = c.ecx + c.ebx * 4;  // 0044BB9F lea ebp, [ecx+ebx*4]
    }
    Push(c, c.ebp);  // 0044BBA2 push ebp
    Push(c, c.edi);  // 0044BBA3 push edi
    CallAt(c, R32(0x922888u), 0x0044BBAA);  // 0044BBA4 call [0x00922888]
    c.esp = c.esp + 0x8u;  // 0044BBAA add esp, 0x08
    c.eax = 0x1EAC1477u;  // 0044BBAD mov eax, 0x1EAC1477
    Push(c, c.eax);  // 0044BBB2 push eax
    Push(c, c.ecx);  // 0044BBB3 push ecx
    c.eax = c.esp;  // 0044BBB4 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0044BBB6 mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 0044BBBA mov [eax], edi
    CallAt(c, 0x0011E570, 0x0044BBC1);  // 0044BBBC call 0x0011E570
    c.eax = R32(c.esp + 0x34u);  // 0044BBC1 mov eax, [esp+0x34]
    c.esp = c.esp + 0x8u;  // 0044BBC5 add esp, 0x08
    if (c.ebx >= c.eax) {  // 0044BBCA jb 0x0044BBE4
        c.edx = c.ebx + 0x4u;  // 0044BBCC lea edx, [ebx+0x04]
        Push(c, c.edx);  // 0044BBCF push edx
        c.eax = c.ebx + 0x1u;  // 0044BBD0 lea eax, [ebx+0x01]
        Push(c, c.eax);  // 0044BBD3 push eax
        c.ecx = c.esp + 0x2Cu;  // 0044BBD4 lea ecx, [esp+0x2C]
        CallAt(c, 0x0045C4A0, 0x0044BBDD);  // 0044BBD8 call 0x0045C4A0
        c.ecx = R32(c.esp + 0x24u);  // 0044BBDD mov ecx, [esp+0x24]
        c.ebp = c.ecx + c.ebx * 4;  // 0044BBE1 lea ebp, [ecx+ebx*4]
    }
    c.edx = c.esp + 0x108u;  // 0044BBE4 lea edx, [esp+0x108]
    Push(c, c.edx);  // 0044BBEB push edx
    c.ecx = c.ebp;  // 0044BBEC mov ecx, ebp
    CallAt(c, 0x00119C90, 0x0044BBF3);  // 0044BBEE call 0x00119C90
    Push(c, c.eax);  // 0044BBF3 push eax
    c.eax = c.esp + 0x160u;  // 0044BBF4 lea eax, [esp+0x160]
    Push(c, c.eax);  // 0044BBFB push eax
    W8(c.esp + 0x1A4u, uint8_t(0x14u));  // 0044BBFC mov byte ptr [esp+0x1A4], 0x14
    CallAt(c, 0x0011D8B0, 0x0044BC09);  // 0044BC04 call 0x0011D8B0
    c.esi = R32(c.eax);  // 0044BC09 mov esi, [eax]
    c.esp = c.esp + 0x8u;  // 0044BC0B add esp, 0x08
    c.ecx = c.esp + 0x108u;  // 0044BC0E lea ecx, [esp+0x108]
    W8(c.esp + 0x19Cu, uint8_t(0x7u));  // 0044BC15 mov byte ptr [esp+0x19C], 0x07
    CallAt(c, 0x0011D640, 0x0044BC22);  // 0044BC1D call 0x0011D640
    if (c.esi == 0xADC6C4F7u) {  // 0044BC28 jnz 0x0044BCDE
        if (c.ebx >= R32(c.esp + 0x2Cu)) {  // 0044BC32 jb 0x0044BC4C
            c.ecx = c.ebx + 0x4u;  // 0044BC34 lea ecx, [ebx+0x04]
            Push(c, c.ecx);  // 0044BC37 push ecx
            c.edx = c.ebx + 0x1u;  // 0044BC38 lea edx, [ebx+0x01]
            Push(c, c.edx);  // 0044BC3B push edx
            c.ecx = c.esp + 0x2Cu;  // 0044BC3C lea ecx, [esp+0x2C]
            CallAt(c, 0x0045C4A0, 0x0044BC45);  // 0044BC40 call 0x0045C4A0
            c.eax = R32(c.esp + 0x24u);  // 0044BC45 mov eax, [esp+0x24]
            c.ebp = c.eax + c.ebx * 4;  // 0044BC49 lea ebp, [eax+ebx*4]
        }
        c.ecx = R32(c.ebp);  // 0044BC4C mov ecx, [ebp]
        Push(c, c.ecx);  // 0044BC4F push ecx
        c.edx = c.esp + 0x50u;  // 0044BC50 lea edx, [esp+0x50]
        Push(c, c.edx);  // 0044BC54 push edx
        CallAt(c, 0x0018B650, 0x0044BC5A);  // 0044BC55 call 0x0018B650
        c.esp = c.esp + 0x8u;  // 0044BC5A add esp, 0x08
        ua = c.ebx; ub = R32(c.esp + 0x2Cu);
        W8(c.esp + 0x19Cu, uint8_t(0x15u));  // 0044BC61 mov byte ptr [esp+0x19C], 0x15
        if (ua >= ub) {  // 0044BC69 jb 0x0044BC83
            c.eax = c.ebx + 0x4u;  // 0044BC6B lea eax, [ebx+0x04]
            Push(c, c.eax);  // 0044BC6E push eax
            c.ecx = c.ebx + 0x1u;  // 0044BC6F lea ecx, [ebx+0x01]
            Push(c, c.ecx);  // 0044BC72 push ecx
            c.ecx = c.esp + 0x2Cu;  // 0044BC73 lea ecx, [esp+0x2C]
            CallAt(c, 0x0045C4A0, 0x0044BC7C);  // 0044BC77 call 0x0045C4A0
            c.edx = R32(c.esp + 0x24u);  // 0044BC7C mov edx, [esp+0x24]
            c.ebp = c.edx + c.ebx * 4;  // 0044BC80 lea ebp, [edx+ebx*4]
        }
        c.eax = R32(c.ebp);  // 0044BC83 mov eax, [ebp]
        Push(c, c.eax);  // 0044BC86 push eax
        c.ecx = c.esp + 0xF4u;  // 0044BC87 lea ecx, [esp+0xF4]
        Push(c, c.ecx);  // 0044BC8E push ecx
        CallAt(c, 0x0018B540, 0x0044BC94);  // 0044BC8F call 0x0018B540
        c.edx = R32(c.esp + 0xF8u);  // 0044BC94 mov edx, [esp+0xF8]
        c.esp = c.esp + 0x8u;  // 0044BC9B add esp, 0x08
        Push(c, c.edx);  // 0044BC9E push edx
        c.eax = c.esp + 0x50u;  // 0044BC9F lea eax, [esp+0x50]
        Push(c, c.eax);  // 0044BCA3 push eax
        c.ecx = c.esp + 0x160u;  // 0044BCA4 lea ecx, [esp+0x160]
        Push(c, c.ecx);  // 0044BCAB push ecx
        CallAt(c, 0x0011D8B0, 0x0044BCB1);  // 0044BCAC call 0x0011D8B0
        c.edx = R32(c.eax);  // 0044BCB1 mov edx, [eax]
        c.esp = c.esp + 0x8u;  // 0044BCB3 add esp, 0x08
        Push(c, c.edx);  // 0044BCB6 push edx
        Push(c, c.ecx);  // 0044BCB7 push ecx
        c.eax = c.esp;  // 0044BCB8 mov eax, esp
        W32(c.esp + 0x1Cu, c.esp);  // 0044BCBA mov [esp+0x1C], esp
        W32(c.eax, c.edi);  // 0044BCBE mov [eax], edi
        CallAt(c, 0x00420BC0, 0x0044BCC5);  // 0044BCC0 call 0x00420BC0
        c.esp = c.esp + 0xCu;  // 0044BCC5 add esp, 0x0C
        c.ecx = c.esp + 0x4Cu;  // 0044BCC8 lea ecx, [esp+0x4C]
        W8(c.esp + 0x19Cu, uint8_t(0x7u));  // 0044BCCC mov byte ptr [esp+0x19C], 0x07
        CallAt(c, 0x0011D640, 0x0044BCD9);  // 0044BCD4 call 0x0011D640
        goto loc_0044CE11;  // 0044BCD9 jmp 0x0044CE11
    }
    if (c.esi == 0x4520E6Du) {  // 0044BCE4 jnz 0x0044BD37
        c.eax = c.esp + 0x164u;  // 0044BCE6 lea eax, [esp+0x164]
        Push(c, c.edi);  // 0044BCED push edi
        Push(c, c.eax);  // 0044BCEE push eax
        CallAt(c, R32(0x922B20u), 0x0044BCF5);  // 0044BCEF call [0x00922B20]
        c.ecx = R32(c.eax);  // 0044BCF5 mov ecx, [eax]
        W32(c.esp + 0x150u, c.ecx);  // 0044BCF7 mov [esp+0x150], ecx
        c.edx = R32(c.eax + 0x4u);  // 0044BCFE mov edx, [eax+0x04]
        Push(c, 0x3F800000u);  // 0044BD01 push 0x3F800000
        Push(c, 0x44FA0000u);  // 0044BD06 push 0x44FA0000
        W32(c.esp + 0x15Cu, c.edx);  // 0044BD0B mov [esp+0x15C], edx
        c.eax = R32(c.eax + 0x8u);  // 0044BD12 mov eax, [eax+0x08]
        c.ecx = c.esp + 0x158u;  // 0044BD15 lea ecx, [esp+0x158]
        Push(c, 0x43000000u);  // 0044BD1C push 0x43000000
        Push(c, c.ecx);  // 0044BD21 push ecx
        W32(c.esp + 0x168u, c.eax);  // 0044BD22 mov [esp+0x168], eax
        CallAt(c, R32(0x922428u), 0x0044BD2F);  // 0044BD29 call [0x00922428]
        c.esp = c.esp + 0x18u;  // 0044BD2F add esp, 0x18
        goto loc_0044CE11;  // 0044BD32 jmp 0x0044CE11
    }
    if (c.esi == 0xB8758C91u) {  // 0044BD3D jnz 0x0044BD80
        Push(c, c.edi);  // 0044BD3F push edi
        CallAt(c, 0x0011DB20, 0x0044BD45);  // 0044BD40 call 0x0011DB20
        c.esi = c.eax;  // 0044BD45 mov esi, eax
        c.esp = c.esp + 0x4u;  // 0044BD47 add esp, 0x04
        if (c.esi == 0) {  // 0044BD4C jnz 0x0044BD53
            c.esi = 0x922E94u;  // 0044BD4E mov esi, 0x922E94
        }
        Push(c, 0xF895A04Cu);  // 0044BD53 push 0xF895A04C
        c.ecx = c.esi;  // 0044BD58 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0044BD5F);  // 0044BD5A call 0x0011DB70
        if (c.eax == 0) {  // 0044BD61 jnz 0x0044BD75
            c.eax = R32(0x922EB4u);  // 0044BD63 mov eax, [0x00922EB4]
            Push(c, c.eax);  // 0044BD68 push eax
            Push(c, 0xF895A04Cu);  // 0044BD69 push 0xF895A04C
            c.ecx = c.esi;  // 0044BD6E mov ecx, esi
            CallAt(c, 0x0011EA10, 0x0044BD75);  // 0044BD70 call 0x0011EA10
        }
        W32(c.eax, 0xE2AAA9BEu);  // 0044BD75 mov dword ptr [eax], 0xE2AAA9BE
        goto loc_0044CE11;  // 0044BD7B jmp 0x0044CE11
    }
    if (c.esi == 0xE8055CDu) {  // 0044BD86 jnz 0x0044BDA4
        Push(c, c.ecx);  // 0044BD88 push ecx
        c.eax = c.esp;  // 0044BD89 mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 0044BD8B mov [esp+0x14], esp
        W32(c.eax, c.edi);  // 0044BD8F mov [eax], edi
        CallAt(c, 0x00422A60, 0x0044BD96);  // 0044BD91 call 0x00422A60
        c.esp = c.esp + 0x4u;  // 0044BD96 add esp, 0x04
        W32(c.eax, 0x6DCBB51Fu);  // 0044BD99 mov dword ptr [eax], 0x6DCBB51F
        goto loc_0044CE11;  // 0044BD9F jmp 0x0044CE11
    }
    if (c.esi == 0x84B9EA40u) {  // 0044BDAA jnz 0x0044BDC8
        Push(c, c.ecx);  // 0044BDAC push ecx
        c.eax = c.esp;  // 0044BDAD mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 0044BDAF mov [esp+0x14], esp
        W32(c.eax, c.edi);  // 0044BDB3 mov [eax], edi
        CallAt(c, 0x00422A60, 0x0044BDBA);  // 0044BDB5 call 0x00422A60
        c.esp = c.esp + 0x4u;  // 0044BDBA add esp, 0x04
        W32(c.eax, 0xEDC5F00Cu);  // 0044BDBD mov dword ptr [eax], 0xEDC5F00C
        goto loc_0044CE11;  // 0044BDC3 jmp 0x0044CE11
    }
    if (c.esi == 0x64845C4Bu) {  // 0044BDCE jnz 0x0044BDF6
        Push(c, c.esi);  // 0044BDD0 push esi
        Push(c, c.edi);  // 0044BDD1 push edi
        CallAt(c, R32(0x9221A4u), 0x0044BDD8);  // 0044BDD2 call [0x009221A4]
        c.esp = c.esp + 0x4u;  // 0044BDD8 add esp, 0x04
        c.eax = c.esp;  // 0044BDDB mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 0044BDDD mov [esp+0x14], esp
        W32(c.eax, c.edi);  // 0044BDE1 mov [eax], edi
        CallAt(c, 0x00422F90, 0x0044BDE8);  // 0044BDE3 call 0x00422F90
        c.esp = c.esp + 0x4u;  // 0044BDE8 add esp, 0x04
        W32(c.eax, 0x1u);  // 0044BDEB mov dword ptr [eax], 0x01
        goto loc_0044CE11;  // 0044BDF1 jmp 0x0044CE11
    }
    if (c.esi == 0x24F76131u) {  // 0044BDFC jnz 0x0044BE24
        Push(c, c.esi);  // 0044BDFE push esi
        Push(c, c.edi);  // 0044BDFF push edi
        CallAt(c, R32(0x9221A4u), 0x0044BE06);  // 0044BE00 call [0x009221A4]
        c.esp = c.esp + 0x4u;  // 0044BE06 add esp, 0x04
        c.eax = c.esp;  // 0044BE09 mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 0044BE0B mov [esp+0x14], esp
        W32(c.eax, c.edi);  // 0044BE0F mov [eax], edi
        CallAt(c, 0x00422F90, 0x0044BE16);  // 0044BE11 call 0x00422F90
        c.esp = c.esp + 0x4u;  // 0044BE16 add esp, 0x04
        W32(c.eax, 0x0u);  // 0044BE19 mov dword ptr [eax], 0x00
        goto loc_0044CE11;  // 0044BE1F jmp 0x0044CE11
    }
    if (c.esi == 0xE2588431u) {  // 0044BE2A jnz 0x0044BE53
        Push(c, c.ecx);  // 0044BE2C push ecx
        c.ecx = c.esp;  // 0044BE2D mov ecx, esp
        W32(c.esp + 0x14u, c.esp);  // 0044BE2F mov [esp+0x14], esp
        Push(c, 0x7F81A8u);  // 0044BE33 push 0x7F81A8
        CallAt(c, 0x0011EB50, 0x0044BE3D);  // 0044BE38 call 0x0011EB50
        Push(c, c.ecx);  // 0044BE3D push ecx
        c.eax = c.esp;  // 0044BE3E mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 0044BE40 mov [esp+0x18], esp
        W32(c.eax, c.edi);  // 0044BE44 mov [eax], edi
        CallAt(c, 0x00444270, 0x0044BE4B);  // 0044BE46 call 0x00444270
        c.esp = c.esp + 0x8u;  // 0044BE4B add esp, 0x08
        goto loc_0044CE11;  // 0044BE4E jmp 0x0044CE11
    }
    if (c.esi == 0xE4588431u) {  // 0044BE59 jnz 0x0044BE82
        Push(c, c.ecx);  // 0044BE5B push ecx
        c.ecx = c.esp;  // 0044BE5C mov ecx, esp
        W32(c.esp + 0x14u, c.esp);  // 0044BE5E mov [esp+0x14], esp
        Push(c, 0x7F81A8u);  // 0044BE62 push 0x7F81A8
        CallAt(c, 0x0011EB50, 0x0044BE6C);  // 0044BE67 call 0x0011EB50
        Push(c, c.ecx);  // 0044BE6C push ecx
        c.eax = c.esp;  // 0044BE6D mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 0044BE6F mov [esp+0x18], esp
        W32(c.eax, c.edi);  // 0044BE73 mov [eax], edi
        CallAt(c, 0x00444270, 0x0044BE7A);  // 0044BE75 call 0x00444270
        c.esp = c.esp + 0x8u;  // 0044BE7A add esp, 0x08
        goto loc_0044CE11;  // 0044BE7D jmp 0x0044CE11
    }
    if (c.esi == 0x2BC16EAAu) {  // 0044BE88 jnz 0x0044BF7A
        LoadSS(c, 0, R32(0x83EC24u));  // 0044BE8E movss xmm0, dword ptr [0x0083EC24]
        Push(c, c.ecx);  // 0044BE96 push ecx
        c.eax = c.esp;  // 0044BE97 mov eax, esp
        W32(c.eax, 0x64u);  // 0044BE99 mov dword ptr [eax], 0x64
        W32(c.esp + 0x14u, c.esp);  // 0044BE9F mov [esp+0x14], esp
        Push(c, c.ecx);  // 0044BEA3 push ecx
        c.eax = c.esp;  // 0044BEA4 mov eax, esp
        W32(c.eax, 0x3E8u);  // 0044BEA6 mov dword ptr [eax], 0x3E8
        W32(c.esp + 0x18u, c.esp);  // 0044BEAC mov [esp+0x18], esp
        Push(c, c.ecx);  // 0044BEB0 push ecx
        c.eax = c.esp;  // 0044BEB1 mov eax, esp
        W32(c.eax, 0x180u);  // 0044BEB3 mov dword ptr [eax], 0x180
        c.edx = R32(0x922EA4u);  // 0044BEB9 mov edx, [0x00922EA4]
        W32(c.esp + 0x1Cu, c.esp);  // 0044BEBF mov [esp+0x1C], esp
        Push(c, c.edx);  // 0044BEC3 push edx
        Push(c, c.ecx);  // 0044BEC4 push ecx
        c.eax = c.esp;  // 0044BEC5 mov eax, esp
        W32(c.eax, c.xmm[0].u[0]);  // 0044BEC7 movss [eax], xmm0
        c.eax = R32(0x922EBCu);  // 0044BECB mov eax, [0x00922EBC]
        W32(c.esp + 0x24u, c.esp);  // 0044BED0 mov [esp+0x24], esp
        Push(c, c.eax);  // 0044BED4 push eax
        Push(c, c.ecx);  // 0044BED5 push ecx
        c.eax = c.esp;  // 0044BED6 mov eax, esp
        W32(c.esp + 0x2Cu, c.esp);  // 0044BED8 mov [esp+0x2C], esp
        W32(c.eax, c.edi);  // 0044BEDC mov [eax], edi
        CallAt(c, 0x00171920, 0x0044BEE3);  // 0044BEDE call 0x00171920
        c.esp = c.esp + 0x1Cu;  // 0044BEE3 add esp, 0x1C
        c.eax = 0x3F07B70Au;  // 0044BEE6 mov eax, 0x3F07B70A
        Push(c, c.eax);  // 0044BEEB push eax
        Push(c, c.ecx);  // 0044BEEC push ecx
        c.eax = c.esp;  // 0044BEED mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 0044BEEF mov [esp+0x18], esp
        W32(c.eax, c.edi);  // 0044BEF3 mov [eax], edi
        CallAt(c, 0x0011E570, 0x0044BEFA);  // 0044BEF5 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0044BEFA add esp, 0x08
        Push(c, 0x7F65D8u);  // 0044BEFD push 0x7F65D8
        c.ecx = c.esp + 0x54u;  // 0044BF02 lea ecx, [esp+0x54]
        CallAt(c, 0x0011EB50, 0x0044BF0B);  // 0044BF06 call 0x0011EB50
        Push(c, 0x0u);  // 0044BF0B push 0x00
        c.eax = 0xD786B4Cu;  // 0044BF0D mov eax, 0xD786B4C
        Push(c, c.eax);  // 0044BF12 push eax
        c.ecx = c.esp + 0x58u;  // 0044BF13 lea ecx, [esp+0x58]
        Push(c, c.ecx);  // 0044BF17 push ecx
        c.edx = c.esp + 0x2Cu;  // 0044BF18 lea edx, [esp+0x2C]
        Push(c, c.edx);  // 0044BF1C push edx
        W8(c.esp + 0x1ACu, uint8_t(0x16u));  // 0044BF1D mov byte ptr [esp+0x1AC], 0x16
        CallAt(c, 0x0011A2E0, 0x0044BF2A);  // 0044BF25 call 0x0011A2E0
        c.esp = c.esp + 0x10u;  // 0044BF2A add esp, 0x10
        c.ecx = c.esp + 0x50u;  // 0044BF2D lea ecx, [esp+0x50]
        W8(c.esp + 0x19Cu, uint8_t(0x7u));  // 0044BF31 mov byte ptr [esp+0x19C], 0x07
        CallAt(c, 0x0011D640, 0x0044BF3E);  // 0044BF39 call 0x0011D640
        c.esi = R32(c.esp + 0x20u);  // 0044BF3E mov esi, [esp+0x20]
        Push(c, c.esi);  // 0044BF42 push esi
        CallAt(c, R32(0x922B90u), 0x0044BF49);  // 0044BF43 call [0x00922B90]
        c.ebp = c.eax + 0x32u;  // 0044BF49 lea ebp, [eax+0x32]
        c.esp = c.esp + 0x4u;  // 0044BF4C add esp, 0x04
        c.eax = c.esp + 0x17Cu;  // 0044BF4F lea eax, [esp+0x17C]
        Push(c, c.eax);  // 0044BF56 push eax
        c.ecx = c.esp + 0x24u;  // 0044BF57 lea ecx, [esp+0x24]
        CallAt(c, 0x00119DA0, 0x0044BF60);  // 0044BF5B call 0x00119DA0
        Push(c, c.eax);  // 0044BF60 push eax
        Push(c, c.ecx);  // 0044BF61 push ecx
        c.xmm[0].f[0] = float(int32_t(c.ebp));  // 0044BF62 cvtsi2ss xmm0, ebp
        W32(c.esp, c.xmm[0].u[0]);  // 0044BF66 movss [esp], xmm0
        Push(c, c.esi);  // 0044BF6B push esi
        CallAt(c, R32(0x922558u), 0x0044BF72);  // 0044BF6C call [0x00922558]
        c.esp = c.esp + 0xCu;  // 0044BF72 add esp, 0x0C
        goto loc_0044CE11;  // 0044BF75 jmp 0x0044CE11
    }
    if (c.esi == 0xA661FF71u) {  // 0044BF80 jnz 0x0044BFF0
        Push(c, 0x7F759Cu);  // 0044BF82 push 0x7F759C
        c.ecx = c.esp + 0x38u;  // 0044BF87 lea ecx, [esp+0x38]
        CallAt(c, 0x0011EB50, 0x0044BF90);  // 0044BF8B call 0x0011EB50
        Push(c, 0x0u);  // 0044BF90 push 0x00
        c.eax = 0xD786B4Cu;  // 0044BF92 mov eax, 0xD786B4C
        Push(c, c.eax);  // 0044BF97 push eax
        c.ecx = c.esp + 0x3Cu;  // 0044BF98 lea ecx, [esp+0x3C]
        Push(c, c.ecx);  // 0044BF9C push ecx
        c.edx = c.esp + 0xDCu;  // 0044BF9D lea edx, [esp+0xDC]
        Push(c, c.edx);  // 0044BFA4 push edx
        W8(c.esp + 0x1ACu, uint8_t(0x17u));  // 0044BFA5 mov byte ptr [esp+0x1AC], 0x17
        CallAt(c, 0x0011A2E0, 0x0044BFB2);  // 0044BFAD call 0x0011A2E0
        c.esp = c.esp + 0x10u;  // 0044BFB2 add esp, 0x10
        c.ecx = c.esp + 0x34u;  // 0044BFB5 lea ecx, [esp+0x34]
        W8(c.esp + 0x19Cu, uint8_t(0x7u));  // 0044BFB9 mov byte ptr [esp+0x19C], 0x07
        CallAt(c, 0x0011D640, 0x0044BFC6);  // 0044BFC1 call 0x0011D640
        Push(c, c.ecx);  // 0044BFC6 push ecx
        c.ecx = R32(c.esp + 0xD4u);  // 0044BFC7 mov ecx, [esp+0xD4]
        c.eax = c.esp;  // 0044BFCE mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 0044BFD0 mov [esp+0x14], esp
        Push(c, 0x420A70u);  // 0044BFD4 push 0x420A70
        Push(c, 0x0u);  // 0044BFD9 push 0x00
        Push(c, 0x0u);  // 0044BFDB push 0x00
        Push(c, 0x0u);  // 0044BFDD push 0x00
        Push(c, 0x0u);  // 0044BFDF push 0x00
        W32(c.eax, c.ecx);  // 0044BFE1 mov [eax], ecx
        CallAt(c, 0x0011A910, 0x0044BFE8);  // 0044BFE3 call 0x0011A910
        c.esp = c.esp + 0x18u;  // 0044BFE8 add esp, 0x18
        goto loc_0044CE11;  // 0044BFEB jmp 0x0044CE11
    }
    if (c.esi != 0x9CFF3BC2u) goto loc_0044C281;  // 0044BFF6 jnz 0x0044C281
    c.ebx = 0u;  // 0044BFFC xor ebx, ebx
    W32(c.esp + 0x6Cu, c.ebx);  // 0044BFFE mov [esp+0x6C], ebx
    W32(c.esp + 0x70u, c.ebx);  // 0044C002 mov [esp+0x70], ebx
    W32(c.esp + 0x74u, c.ebx);  // 0044C006 mov [esp+0x74], ebx
    Push(c, 0x7F774Cu);  // 0044C00A push 0x7F774C
    c.ecx = c.esp + 0xB0u;  // 0044C00F lea ecx, [esp+0xB0]
    W8(c.esp + 0x1A0u, uint8_t(0x18u));  // 0044C016 mov byte ptr [esp+0x1A0], 0x18
    CallAt(c, 0x0011EB50, 0x0044C023);  // 0044C01E call 0x0011EB50
    Push(c, c.ebx);  // 0044C023 push ebx
    c.edx = c.esp + 0x70u;  // 0044C024 lea edx, [esp+0x70]
    Push(c, c.edx);  // 0044C028 push edx
    c.eax = 0xD786B4Cu;  // 0044C029 mov eax, 0xD786B4C
    Push(c, c.eax);  // 0044C02E push eax
    c.eax = c.esp + 0xB8u;  // 0044C02F lea eax, [esp+0xB8]
    Push(c, c.eax);  // 0044C036 push eax
    W8(c.esp + 0x1ACu, uint8_t(0x19u));  // 0044C037 mov byte ptr [esp+0x1AC], 0x19
    CallAt(c, 0x0011F5D0, 0x0044C044);  // 0044C03F call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0044C044 add esp, 0x10
    c.ecx = c.esp + 0xACu;  // 0044C047 lea ecx, [esp+0xAC]
    W8(c.esp + 0x19Cu, uint8_t(0x18u));  // 0044C04E mov byte ptr [esp+0x19C], 0x18
    CallAt(c, 0x0011D640, 0x0044C05B);  // 0044C056 call 0x0011D640
    W32(c.esp + 0x8Cu, c.ebx);  // 0044C05B mov [esp+0x8C], ebx
    W32(c.esp + 0x90u, c.ebx);  // 0044C062 mov [esp+0x90], ebx
    W32(c.esp + 0x94u, c.ebx);  // 0044C069 mov [esp+0x94], ebx
    Push(c, 0x82DDA8u);  // 0044C070 push 0x82DDA8
    c.ecx = c.esp + 0xA4u;  // 0044C075 lea ecx, [esp+0xA4]
    W8(c.esp + 0x1A0u, uint8_t(0x1Au));  // 0044C07C mov byte ptr [esp+0x1A0], 0x1A
    CallAt(c, 0x0011EB50, 0x0044C089);  // 0044C084 call 0x0011EB50
    Push(c, 0x7F607Cu);  // 0044C089 push 0x7F607C
    c.ecx = c.esp + 0xB8u;  // 0044C08E lea ecx, [esp+0xB8]
    W8(c.esp + 0x1A0u, uint8_t(0x1Bu));  // 0044C095 mov byte ptr [esp+0x1A0], 0x1B
    CallAt(c, 0x0011EB50, 0x0044C0A2);  // 0044C09D call 0x0011EB50
    c.ecx = c.esp + 0x8Cu;  // 0044C0A2 lea ecx, [esp+0x8C]
    Push(c, c.ecx);  // 0044C0A9 push ecx
    c.edx = c.esp + 0xA4u;  // 0044C0AA lea edx, [esp+0xA4]
    Push(c, c.edx);  // 0044C0B1 push edx
    c.eax = c.esp + 0xBCu;  // 0044C0B2 lea eax, [esp+0xBC]
    Push(c, c.eax);  // 0044C0B9 push eax
    W8(c.esp + 0x1A8u, uint8_t(0x1Cu));  // 0044C0BA mov byte ptr [esp+0x1A8], 0x1C
    CallAt(c, 0x0011F1B0, 0x0044C0C7);  // 0044C0C2 call 0x0011F1B0
    c.esp = c.esp + 0xCu;  // 0044C0C7 add esp, 0x0C
    c.ecx = c.esp + 0xB4u;  // 0044C0CA lea ecx, [esp+0xB4]
    W8(c.esp + 0x19Cu, uint8_t(0x1Bu));  // 0044C0D1 mov byte ptr [esp+0x19C], 0x1B
    CallAt(c, 0x0011D640, 0x0044C0DE);  // 0044C0D9 call 0x0011D640
    c.ecx = c.esp + 0xA0u;  // 0044C0DE lea ecx, [esp+0xA0]
    W8(c.esp + 0x19Cu, uint8_t(0x1Au));  // 0044C0E5 mov byte ptr [esp+0x19C], 0x1A
    CallAt(c, 0x0011D640, 0x0044C0F2);  // 0044C0ED call 0x0011D640
    c.edx = R32(c.esp + 0x74u);  // 0044C0F2 mov edx, [esp+0x74]
    c.eax = 0u;  // 0044C0F6 xor eax, eax
    c.ebp = 0u;  // 0044C0F8 xor ebp, ebp
    c.esi = 0u;  // 0044C0FA xor esi, esi
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebx)) ? 1u : 0u);  // 0044C0FE setnle al
    if (c.eax == c.ebx) goto loc_0044C243;  // 0044C103 jz 0x0044C243
    c.esp = c.esp;  // 0044C109 lea esp, [esp]
loc_0044C110:
    Push(c, c.esi);  // 0044C110 push esi
    c.ecx = c.esp + 0x70u;  // 0044C111 lea ecx, [esp+0x70]
    CallAt(c, 0x0045CB70, 0x0044C11A);  // 0044C115 call 0x0045CB70
    c.eax = R32(c.eax);  // 0044C11A mov eax, [eax]
    Push(c, c.eax);  // 0044C11C push eax
    CallAt(c, R32(0x92221Cu), 0x0044C123);  // 0044C11D call [0x0092221C]
    c.esp = c.esp + 0x4u;  // 0044C123 add esp, 0x04
    if (c.eax == 0) goto loc_0044C22F;  // 0044C128 jz 0x0044C22F
    Push(c, c.esi);  // 0044C12E push esi
    c.ecx = c.esp + 0x70u;  // 0044C12F lea ecx, [esp+0x70]
    CallAt(c, 0x0045CB70, 0x0044C138);  // 0044C133 call 0x0045CB70
    c.eax = R32(c.eax);  // 0044C138 mov eax, [eax]
    Push(c, c.eax);  // 0044C13A push eax
    CallAt(c, R32(0x922210u), 0x0044C141);  // 0044C13B call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0044C141 add esp, 0x04
    if (c.eax == 0) goto loc_0044C22F;  // 0044C146 jz 0x0044C22F
    c.ecx = c.esp + 0x40u;  // 0044C14C lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 0044C150 push ecx
    Push(c, c.esi);  // 0044C151 push esi
    c.ecx = c.esp + 0x74u;  // 0044C152 lea ecx, [esp+0x74]
    W32(c.esp + 0x48u, 0x1u);  // 0044C156 mov dword ptr [esp+0x48], 0x01
    CallAt(c, 0x0045CB70, 0x0044C163);  // 0044C15E call 0x0045CB70
    c.ecx = c.eax;  // 0044C163 mov ecx, eax
    CallAt(c, 0x0011A200, 0x0044C16A);  // 0044C165 call 0x0011A200
    c.edx = c.esp + 0x40u;  // 0044C16A lea edx, [esp+0x40]
    Push(c, c.edx);  // 0044C16E push edx
    Push(c, c.esi);  // 0044C16F push esi
    c.ecx = c.esp + 0x74u;  // 0044C170 lea ecx, [esp+0x74]
    W32(c.esp + 0x48u, 0x0u);  // 0044C174 mov dword ptr [esp+0x48], 0x00
    CallAt(c, 0x0045CB70, 0x0044C181);  // 0044C17C call 0x0045CB70
    c.ecx = c.eax;  // 0044C181 mov ecx, eax
    CallAt(c, 0x0011A220, 0x0044C188);  // 0044C183 call 0x0011A220
    LoadSS(c, 0, R32(0x83EB9Cu));  // 0044C188 movss xmm0, dword ptr [0x0083EB9C]
    c.eax = c.esp + 0x114u;  // 0044C190 lea eax, [esp+0x114]
    Push(c, c.eax);  // 0044C197 push eax
    Push(c, c.esi);  // 0044C198 push esi
    c.ecx = c.esp + 0x74u;  // 0044C199 lea ecx, [esp+0x74]
    W32(c.esp + 0x11Cu, c.xmm[0].u[0]);  // 0044C19D movss [esp+0x11C], xmm0
    CallAt(c, 0x0045CB70, 0x0044C1AB);  // 0044C1A6 call 0x0045CB70
    c.ecx = c.eax;  // 0044C1AB mov ecx, eax
    CallAt(c, 0x0011A1E0, 0x0044C1B2);  // 0044C1AD call 0x0011A1E0
    LoadSS(c, 0, R32(0x7BD0C8u));  // 0044C1B2 movss xmm0, dword ptr [0x007BD0C8]
    c.ecx = c.esp + 0x11Cu;  // 0044C1BA lea ecx, [esp+0x11C]
    Push(c, c.ecx);  // 0044C1C1 push ecx
    Push(c, c.esi);  // 0044C1C2 push esi
    c.ecx = c.esp + 0x74u;  // 0044C1C3 lea ecx, [esp+0x74]
    W32(c.esp + 0x124u, c.xmm[0].u[0]);  // 0044C1C7 movss [esp+0x124], xmm0
    CallAt(c, 0x0045CB70, 0x0044C1D5);  // 0044C1D0 call 0x0045CB70
    c.ecx = c.eax;  // 0044C1D5 mov ecx, eax
    CallAt(c, 0x0011A290, 0x0044C1DC);  // 0044C1D7 call 0x0011A290
    Push(c, c.ebp);  // 0044C1DC push ebp
    c.ecx = c.esp + 0x90u;  // 0044C1DD lea ecx, [esp+0x90]
    CallAt(c, 0x0045CEB0, 0x0044C1E9);  // 0044C1E4 call 0x0045CEB0
    Push(c, c.esi);  // 0044C1E9 push esi
    c.ecx = c.esp + 0x70u;  // 0044C1EA lea ecx, [esp+0x70]
    c.ebx = c.eax;  // 0044C1EE mov ebx, eax
    CallAt(c, 0x0045CB70, 0x0044C1F5);  // 0044C1F0 call 0x0045CB70
    c.eax = R32(c.eax);  // 0044C1F5 mov eax, [eax]
    Push(c, c.ebx);  // 0044C1F7 push ebx
    Push(c, c.eax);  // 0044C1F8 push eax
    CallAt(c, R32(0x922688u), 0x0044C1FF);  // 0044C1F9 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0044C1FF add esp, 0x08
    Push(c, c.esi);  // 0044C202 push esi
    c.ecx = c.esp + 0x70u;  // 0044C203 lea ecx, [esp+0x70]
    CallAt(c, 0x0045CB70, 0x0044C20C);  // 0044C207 call 0x0045CB70
    c.edx = R32(c.eax);  // 0044C20C mov edx, [eax]
    Push(c, c.ecx);  // 0044C20E push ecx
    c.ecx = c.esp;  // 0044C20F mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0044C211 mov [esp+0x14], esp
    Push(c, 0x41CD00u);  // 0044C215 push 0x41CD00
    Push(c, 0x0u);  // 0044C21A push 0x00
    Push(c, 0x0u);  // 0044C21C push 0x00
    Push(c, 0x0u);  // 0044C21E push 0x00
    Push(c, 0x0u);  // 0044C220 push 0x00
    W32(c.ecx, c.edx);  // 0044C222 mov [ecx], edx
    CallAt(c, 0x0011A910, 0x0044C229);  // 0044C224 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0044C229 add esp, 0x18
    c.ebp = c.ebp + 1u;  // 0044C22C inc ebp
    c.ebx = 0u;  // 0044C22D xor ebx, ebx
loc_0044C22F:
    c.edx = R32(c.esp + 0x74u);  // 0044C22F mov edx, [esp+0x74]
    c.esi = c.esi + 1u;  // 0044C233 inc esi
    c.eax = 0u;  // 0044C234 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 0044C238 setl al
    if (c.eax != c.ebx) goto loc_0044C110;  // 0044C23D jnz 0x0044C110
loc_0044C243:
    c.eax = R32(c.esp + 0x8Cu);  // 0044C243 mov eax, [esp+0x8C]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x19Cu, uint8_t(0x18u));  // 0044C24C mov byte ptr [esp+0x19C], 0x18
    if (ua != ub) {  // 0044C254 jz 0x0044C25F
        Push(c, c.eax);  // 0044C256 push eax
        CallAt(c, 0x002F5E10, 0x0044C25C);  // 0044C257 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0044C25C add esp, 0x04
    }
    c.eax = R32(c.esp + 0x6Cu);  // 0044C25F mov eax, [esp+0x6C]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x19Cu, uint8_t(0x7u));  // 0044C265 mov byte ptr [esp+0x19C], 0x07
    if (ua == ub) goto loc_0044CE11;  // 0044C26D jz 0x0044CE11
    Push(c, c.eax);  // 0044C273 push eax
    CallAt(c, 0x002F5E10, 0x0044C279);  // 0044C274 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0044C279 add esp, 0x04
    goto loc_0044CE11;  // 0044C27C jmp 0x0044CE11
loc_0044C281:
    if (c.esi == 0xE09C7AE1u) {  // 0044C287 jnz 0x0044C299
        Push(c, c.esi);  // 0044C289 push esi
        Push(c, c.edi);  // 0044C28A push edi
        CallAt(c, R32(0x9221A4u), 0x0044C291);  // 0044C28B call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 0044C291 add esp, 0x08
        goto loc_0044CE11;  // 0044C294 jmp 0x0044CE11
    }
    if (c.esi == 0xF9EA3187u) {  // 0044C29F jnz 0x0044C2DA
        Push(c, 0x64CC593Bu);  // 0044C2A1 push 0x64CC593B
        Push(c, c.edi);  // 0044C2A6 push edi
        CallAt(c, R32(0x9221A4u), 0x0044C2AD);  // 0044C2A7 call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 0044C2AD add esp, 0x08
        c.eax = c.esp + 0x17u;  // 0044C2B0 lea eax, [esp+0x17]
        Push(c, c.eax);  // 0044C2B4 push eax
        Push(c, c.ecx);  // 0044C2B5 push ecx
        c.eax = c.esp;  // 0044C2B6 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 0044C2B8 mov [esp+0x18], esp
        Push(c, 0x438450u);  // 0044C2BC push 0x438450
        Push(c, 0x0u);  // 0044C2C1 push 0x00
        Push(c, 0x0u);  // 0044C2C3 push 0x00
        Push(c, 0x0u);  // 0044C2C5 push 0x00
        Push(c, 0x0u);  // 0044C2C7 push 0x00
        W8(c.esp + 0x33u, uint8_t(0x1u));  // 0044C2C9 mov byte ptr [esp+0x33], 0x01
        W32(c.eax, c.edi);  // 0044C2CE mov [eax], edi
        CallAt(c, 0x0045B810, 0x0044C2D5);  // 0044C2D0 call 0x0045B810
        goto loc_0044CE0E;  // 0044C2D5 jmp 0x0044CE0E
    }
    if (c.esi == 0x4406AD4Au) {  // 0044C2E0 jnz 0x0044C350
        Push(c, 0x64CC593Bu);  // 0044C2E2 push 0x64CC593B
        Push(c, c.edi);  // 0044C2E7 push edi
        CallAt(c, R32(0x9221A4u), 0x0044C2EE);  // 0044C2E8 call [0x009221A4]
        c.ecx = R32(c.esp + 0xB8u);  // 0044C2EE mov ecx, [esp+0xB8]
        Push(c, c.ecx);  // 0044C2F5 push ecx
        c.edx = c.esp + 0x130u;  // 0044C2F6 lea edx, [esp+0x130]
        Push(c, c.edx);  // 0044C2FD push edx
        CallAt(c, 0x0018B650, 0x0044C303);  // 0044C2FE call 0x0018B650
        c.esp = c.esp + 0x10u;  // 0044C303 add esp, 0x10
        Push(c, c.eax);  // 0044C306 push eax
        c.eax = c.esp + 0x1Bu;  // 0044C307 lea eax, [esp+0x1B]
        Push(c, c.eax);  // 0044C30B push eax
        Push(c, c.ecx);  // 0044C30C push ecx
        c.eax = c.esp;  // 0044C30D mov eax, esp
        W32(c.esp + 0x1Cu, c.esp);  // 0044C30F mov [esp+0x1C], esp
        Push(c, 0x439E70u);  // 0044C313 push 0x439E70
        Push(c, 0x0u);  // 0044C318 push 0x00
        Push(c, 0x0u);  // 0044C31A push 0x00
        Push(c, 0x0u);  // 0044C31C push 0x00
        Push(c, 0x0u);  // 0044C31E push 0x00
        W8(c.esp + 0x1BCu, uint8_t(0x1Du));  // 0044C320 mov byte ptr [esp+0x1BC], 0x1D
        W8(c.esp + 0x37u, uint8_t(0x0u));  // 0044C328 mov byte ptr [esp+0x37], 0x00
        W32(c.eax, c.edi);  // 0044C32D mov [eax], edi
        CallAt(c, 0x0045B860, 0x0044C334);  // 0044C32F call 0x0045B860
        c.esp = c.esp + 0x20u;  // 0044C334 add esp, 0x20
        c.ecx = c.esp + 0x124u;  // 0044C337 lea ecx, [esp+0x124]
        W8(c.esp + 0x19Cu, uint8_t(0x7u));  // 0044C33E mov byte ptr [esp+0x19C], 0x07
        CallAt(c, 0x0011D640, 0x0044C34B);  // 0044C346 call 0x0011D640
        goto loc_0044CE11;  // 0044C34B jmp 0x0044CE11
    }
    if (c.esi == 0x7E3C96C9u) {  // 0044C356 jnz 0x0044C391
        Push(c, 0x64CC593Bu);  // 0044C358 push 0x64CC593B
        Push(c, c.edi);  // 0044C35D push edi
        CallAt(c, R32(0x9221A4u), 0x0044C364);  // 0044C35E call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 0044C364 add esp, 0x08
        c.ecx = c.esp + 0x17u;  // 0044C367 lea ecx, [esp+0x17]
        Push(c, c.ecx);  // 0044C36B push ecx
        Push(c, c.ecx);  // 0044C36C push ecx
        c.eax = c.esp;  // 0044C36D mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 0044C36F mov [esp+0x18], esp
        Push(c, 0x43C390u);  // 0044C373 push 0x43C390
        Push(c, 0x0u);  // 0044C378 push 0x00
        Push(c, 0x0u);  // 0044C37A push 0x00
        Push(c, 0x0u);  // 0044C37C push 0x00
        Push(c, 0x0u);  // 0044C37E push 0x00
        W8(c.esp + 0x33u, uint8_t(0x1u));  // 0044C380 mov byte ptr [esp+0x33], 0x01
        W32(c.eax, c.edi);  // 0044C385 mov [eax], edi
        CallAt(c, 0x0045B810, 0x0044C38C);  // 0044C387 call 0x0045B810
        goto loc_0044CE0E;  // 0044C38C jmp 0x0044CE0E
    }
    if (c.esi == 0x64CC593Bu) {  // 0044C397 jnz 0x0044C3A9
        Push(c, c.esi);  // 0044C399 push esi
        Push(c, c.edi);  // 0044C39A push edi
        CallAt(c, R32(0x9221A4u), 0x0044C3A1);  // 0044C39B call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 0044C3A1 add esp, 0x08
        goto loc_0044CE11;  // 0044C3A4 jmp 0x0044CE11
    }
    if (c.esi == 0x24BF6441u) {  // 0044C3AF jnz 0x0044C3C1
        Push(c, c.esi);  // 0044C3B1 push esi
        Push(c, c.edi);  // 0044C3B2 push edi
        CallAt(c, R32(0x9221A4u), 0x0044C3B9);  // 0044C3B3 call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 0044C3B9 add esp, 0x08
        goto loc_0044CE11;  // 0044C3BC jmp 0x0044CE11
    }
    if (c.esi == 0xB81AC957u) {  // 0044C3C7 jnz 0x0044C40B
        LoadSS(c, 0, R32(0x83EBF8u));  // 0044C3C9 movss xmm0, dword ptr [0x0083EBF8]
        Push(c, c.ecx);  // 0044C3D1 push ecx
        c.eax = c.esp;  // 0044C3D2 mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 0044C3D4 mov [esp+0x14], esp
        W32(c.eax, 0x64u);  // 0044C3D8 mov dword ptr [eax], 0x64
        Push(c, c.ecx);  // 0044C3DE push ecx
        c.eax = c.esp;  // 0044C3DF mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 0044C3E1 mov [esp+0x18], esp
        W32(c.eax, 0x3E8u);  // 0044C3E5 mov dword ptr [eax], 0x3E8
        Push(c, c.ecx);  // 0044C3EB push ecx
        c.eax = c.esp;  // 0044C3EC mov eax, esp
        W32(c.eax, 0x180u);  // 0044C3EE mov dword ptr [eax], 0x180
        c.eax = R32(0x922EA4u);  // 0044C3F4 mov eax, [0x00922EA4]
        W32(c.esp + 0x138u, c.xmm[0].u[0]);  // 0044C3F9 movss [esp+0x138], xmm0
        c.edx = R32(c.esp + 0x138u);  // 0044C402 mov edx, [esp+0x138]
        goto loc_0044C45E;  // 0044C409 jmp 0x0044C45E
    }
    if (c.esi != 0x572D9A5Eu) goto loc_0044C47E;  // 0044C411 jnz 0x0044C47E
    LoadSS(c, 0, R32(0x83EBF8u));  // 0044C413 movss xmm0, dword ptr [0x0083EBF8]
    Push(c, c.ecx);  // 0044C41B push ecx
    c.eax = c.esp;  // 0044C41C mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0044C41E mov [esp+0x14], esp
    W32(c.eax, 0x64u);  // 0044C422 mov dword ptr [eax], 0x64
    Push(c, c.ecx);  // 0044C428 push ecx
    c.eax = c.esp;  // 0044C429 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0044C42B mov [esp+0x18], esp
    W32(c.eax, 0x3E8u);  // 0044C42F mov dword ptr [eax], 0x3E8
    Push(c, c.ecx);  // 0044C435 push ecx
    c.eax = c.esp;  // 0044C436 mov eax, esp
    W32(c.eax, 0x180u);  // 0044C438 mov dword ptr [eax], 0x180
    W32(c.esp + 0xECu, c.xmm[0].u[0]);  // 0044C43E movss [esp+0xEC], xmm0
    c.edx = R32(c.esp + 0xECu);  // 0044C447 mov edx, [esp+0xEC]
    W32(c.esp + 0xE4u, c.xmm[0].u[0]);  // 0044C44E movss [esp+0xE4], xmm0
    c.eax = R32(c.esp + 0xE4u);  // 0044C457 mov eax, [esp+0xE4]
loc_0044C45E:
    c.ecx = R32(0x922EBCu);  // 0044C45E mov ecx, [0x00922EBC]
    W32(c.esp + 0x1Cu, c.esp);  // 0044C464 mov [esp+0x1C], esp
    Push(c, c.edx);  // 0044C468 push edx
    Push(c, c.eax);  // 0044C469 push eax
    Push(c, c.ecx);  // 0044C46A push ecx
    Push(c, c.ecx);  // 0044C46B push ecx
    c.eax = c.esp;  // 0044C46C mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0044C46E mov [esp+0x2C], esp
    W32(c.eax, c.edi);  // 0044C472 mov [eax], edi
    CallAt(c, 0x00171920, 0x0044C479);  // 0044C474 call 0x00171920
    goto loc_0044CE0E;  // 0044C479 jmp 0x0044CE0E
loc_0044C47E:
    if (c.esi != 0x4B80DC68u) goto loc_0044C507;  // 0044C484 jnz 0x0044C507
    c.edx = c.esp + 0x40u;  // 0044C48A lea edx, [esp+0x40]
    Push(c, c.edx);  // 0044C48E push edx
    c.ecx = c.esp + 0x1A8u;  // 0044C48F lea ecx, [esp+0x1A8]
    W32(c.esp + 0x44u, 0x64u);  // 0044C496 mov dword ptr [esp+0x44], 0x64
    CallAt(c, 0x00119F80, 0x0044C4A3);  // 0044C49E call 0x00119F80
    c.eax = R32(0x921CBCu);  // 0044C4A3 mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 0044C4AA jz 0x0044C4B1
        c.esi = c.eax + 0x4u;  // 0044C4AC lea esi, [eax+0x04]
        goto loc_0044C4B3;  // 0044C4AF jmp 0x0044C4B3
    }
    c.esi = 0u;  // 0044C4B1 xor esi, esi
loc_0044C4B3:
    W8(c.esp + 0xC4u, uint8_t(0x1u));  // 0044C4B3 mov byte ptr [esp+0xC4], 0x01
    c.eax = R32(c.esp + 0xC4u);  // 0044C4BB mov eax, [esp+0xC4]
    Push(c, c.eax);  // 0044C4C2 push eax
    W8(c.esp + 0xF0u, uint8_t(0x0u));  // 0044C4C3 mov byte ptr [esp+0xF0], 0x00
    c.ecx = R32(c.esp + 0xF0u);  // 0044C4CB mov ecx, [esp+0xF0]
    Push(c, c.ecx);  // 0044C4D2 push ecx
    Push(c, c.ecx);  // 0044C4D3 push ecx
    c.ecx = c.esp;  // 0044C4D4 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0044C4D6 mov [esp+0x1C], esp
    Push(c, 0x7F8194u);  // 0044C4DA push 0x7F8194
    CallAt(c, 0x0011EB50, 0x0044C4E4);  // 0044C4DF call 0x0011EB50
    c.edx = R32(c.esi);  // 0044C4E4 mov edx, [esi]
    c.eax = 0x229C91ACu;  // 0044C4E6 mov eax, 0x229C91AC
    Push(c, c.eax);  // 0044C4EB push eax
    Push(c, c.ecx);  // 0044C4EC push ecx
    c.eax = c.esp;  // 0044C4ED mov eax, esp
    W32(c.eax, c.edx);  // 0044C4EF mov [eax], edx
    c.eax = c.esp + 0x50u;  // 0044C4F1 lea eax, [esp+0x50]
    W32(c.esp + 0x24u, c.esp);  // 0044C4F5 mov [esp+0x24], esp
    Push(c, c.eax);  // 0044C4F9 push eax
    CallAt(c, 0x0041A2F0, 0x0044C4FF);  // 0044C4FA call 0x0041A2F0
    c.esp = c.esp + 0x18u;  // 0044C4FF add esp, 0x18
    goto loc_0044CE11;  // 0044C502 jmp 0x0044CE11
loc_0044C507:
    if (c.esi == 0xC473F1DBu) {  // 0044C50D jnz 0x0044C580
        Push(c, 0x7F5E38u);  // 0044C50F push 0x7F5E38
        c.ecx = c.esp + 0xA0u;  // 0044C514 lea ecx, [esp+0xA0]
        CallAt(c, 0x0011EB50, 0x0044C520);  // 0044C51B call 0x0011EB50
        Push(c, 0x0u);  // 0044C520 push 0x00
        c.eax = 0xD786B4Cu;  // 0044C522 mov eax, 0xD786B4C
        Push(c, c.eax);  // 0044C527 push eax
        c.ecx = c.esp + 0xA4u;  // 0044C528 lea ecx, [esp+0xA4]
        Push(c, c.ecx);  // 0044C52F push ecx
        c.edx = c.esp + 0xC4u;  // 0044C530 lea edx, [esp+0xC4]
        Push(c, c.edx);  // 0044C537 push edx
        W8(c.esp + 0x1ACu, uint8_t(0x1Eu));  // 0044C538 mov byte ptr [esp+0x1AC], 0x1E
        CallAt(c, 0x0011A2E0, 0x0044C545);  // 0044C540 call 0x0011A2E0
        c.esp = c.esp + 0x10u;  // 0044C545 add esp, 0x10
        c.ecx = c.esp + 0x9Cu;  // 0044C548 lea ecx, [esp+0x9C]
        W8(c.esp + 0x19Cu, uint8_t(0x7u));  // 0044C54F mov byte ptr [esp+0x19C], 0x07
        CallAt(c, 0x0011D640, 0x0044C55C);  // 0044C557 call 0x0011D640
        c.eax = R32(c.esp + 0xB8u);  // 0044C55C mov eax, [esp+0xB8]
        Push(c, 0x0u);  // 0044C563 push 0x00
        Push(c, 0x0u);  // 0044C565 push 0x00
        Push(c, 0x40A00000u);  // 0044C567 push 0x40A00000
        Push(c, 0xC1F00000u);  // 0044C56C push 0xC1F00000
        Push(c, c.eax);  // 0044C571 push eax
        CallAt(c, R32(0x9227ACu), 0x0044C578);  // 0044C572 call [0x009227AC]
        c.esp = c.esp + 0x14u;  // 0044C578 add esp, 0x14
        goto loc_0044CE11;  // 0044C57B jmp 0x0044CE11
    }
    if (c.esi != 0x7478B567u) goto loc_0044C5BD;  // 0044C586 jnz 0x0044C5BD
    c.eax = R32(0x921CBCu);  // 0044C588 mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 0044C58F jz 0x0044C596
        c.ecx = c.eax + 0x4u;  // 0044C591 lea ecx, [eax+0x04]
        goto loc_0044C598;  // 0044C594 jmp 0x0044C598
    }
    c.ecx = 0u;  // 0044C596 xor ecx, ecx
loc_0044C598:
    Push(c, c.ecx);  // 0044C598 push ecx
    c.eax = c.esp;  // 0044C599 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0044C59B mov [esp+0x14], esp
    Push(c, c.ecx);  // 0044C59F push ecx
    W32(c.eax, 0x65u);  // 0044C5A0 mov dword ptr [eax], 0x65
    c.ecx = R32(c.ecx);  // 0044C5A6 mov ecx, [ecx]
    c.eax = c.esp;  // 0044C5A8 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0044C5AA mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0044C5AE mov [eax], ecx
    CallAt(c, 0x001A9BF0, 0x0044C5B5);  // 0044C5B0 call 0x001A9BF0
    c.esp = c.esp + 0x8u;  // 0044C5B5 add esp, 0x08
    goto loc_0044CE11;  // 0044C5B8 jmp 0x0044CE11
loc_0044C5BD:
    if (c.esi != 0x1C5C341u) goto loc_0044C723;  // 0044C5C3 jnz 0x0044C723
    c.eax = R32(0x921CBCu);  // 0044C5C9 mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 0044C5D0 jz 0x0044C5D7
        c.eax = c.eax + 0x4u;  // 0044C5D2 add eax, 0x04
        goto loc_0044C5D9;  // 0044C5D5 jmp 0x0044C5D9
    }
    c.eax = 0u;  // 0044C5D7 xor eax, eax
loc_0044C5D9:
    c.eax = R32(c.eax);  // 0044C5D9 mov eax, [eax]
    Push(c, 0x429E0D55u);  // 0044C5DB push 0x429E0D55
    Push(c, c.eax);  // 0044C5E0 push eax
    CallAt(c, R32(0x9221A4u), 0x0044C5E7);  // 0044C5E1 call [0x009221A4]
    Push(c, 0x41200000u);  // 0044C5E7 push 0x41200000
    Push(c, c.edi);  // 0044C5EC push edi
    CallAt(c, R32(0x922894u), 0x0044C5F3);  // 0044C5ED call [0x00922894]
    c.esi = R32(0x921CBCu);  // 0044C5F3 mov esi, [0x00921CBC]
    c.esp = c.esp + 0x10u;  // 0044C5F9 add esp, 0x10
    if (c.esi != 0) {  // 0044C5FE jz 0x0044C605
        c.esi = c.esi + 0x4u;  // 0044C600 add esi, 0x04
        goto loc_0044C607;  // 0044C603 jmp 0x0044C607
    }
    c.esi = 0u;  // 0044C605 xor esi, esi
loc_0044C607:
    LoadSS(c, 0, R32(0x7F8190u));  // 0044C607 movss xmm0, dword ptr [0x007F8190]
    W8(c.esp + 0xF4u, uint8_t(0x1u));  // 0044C60F mov byte ptr [esp+0xF4], 0x01
    c.edx = R32(c.esp + 0xF4u);  // 0044C617 mov edx, [esp+0xF4]
    Push(c, c.edx);  // 0044C61E push edx
    W8(c.esp + 0xD8u, uint8_t(0x0u));  // 0044C61F mov byte ptr [esp+0xD8], 0x00
    c.eax = R32(c.esp + 0xD8u);  // 0044C627 mov eax, [esp+0xD8]
    Push(c, c.eax);  // 0044C62E push eax
    Push(c, c.ecx);  // 0044C62F push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 0044C630 mov [esp+0x1C], esp
    c.eax = c.esp;  // 0044C634 mov eax, esp
    Push(c, c.ecx);  // 0044C636 push ecx
    c.ecx = c.esp;  // 0044C637 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0044C639 mov [esp+0x20], esp
    Push(c, 0x7F608Cu);  // 0044C63D push 0x7F608C
    W32(c.eax, c.xmm[0].u[0]);  // 0044C642 movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x0044C64B);  // 0044C646 call 0x0011EB50
    LoadSS(c, 0, R32(0x7C6490u));  // 0044C64B movss xmm0, dword ptr [0x007C6490]
    Push(c, c.ecx);  // 0044C653 push ecx
    c.eax = c.esp;  // 0044C654 mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 0044C656 mov [esp+0x50], esp
    Push(c, c.ecx);  // 0044C65A push ecx
    W32(c.eax, 0x2710u);  // 0044C65B mov dword ptr [eax], 0x2710
    W32(c.esp + 0x54u, c.esp);  // 0044C661 mov [esp+0x54], esp
    c.eax = c.esp;  // 0044C665 mov eax, esp
    Push(c, c.ecx);  // 0044C667 push ecx
    c.ecx = c.esp;  // 0044C668 mov ecx, esp
    W32(c.esp + 0x58u, c.esp);  // 0044C66A mov [esp+0x58], esp
    Push(c, 0x7F817Cu);  // 0044C66E push 0x7F817C
    W8(c.esp + 0x1BCu, uint8_t(0x1Fu));  // 0044C673 mov byte ptr [esp+0x1BC], 0x1F
    W32(c.eax, c.xmm[0].u[0]);  // 0044C67B movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x0044C684);  // 0044C67F call 0x0011EB50
    c.eax = 0x229C91ACu;  // 0044C684 mov eax, 0x229C91AC
    Push(c, c.eax);  // 0044C689 push eax
    Push(c, c.ecx);  // 0044C68A push ecx
    c.ecx = R32(c.esi);  // 0044C68B mov ecx, [esi]
    c.eax = c.esp;  // 0044C68D mov eax, esp
    c.edx = c.esp + 0x184u;  // 0044C68F lea edx, [esp+0x184]
    W32(c.esp + 0x34u, c.esp);  // 0044C696 mov [esp+0x34], esp
    Push(c, c.edx);  // 0044C69A push edx
    W32(c.eax, c.ecx);  // 0044C69B mov [eax], ecx
    W8(c.esp + 0x1C4u, uint8_t(0x7u));  // 0044C69D mov byte ptr [esp+0x1C4], 0x07
    CallAt(c, 0x0044E120, 0x0044C6AA);  // 0044C6A5 call 0x0044E120
    c.esp = c.esp + 0x28u;  // 0044C6AA add esp, 0x28
    Push(c, 0x7F8164u);  // 0044C6AD push 0x7F8164
    c.ecx = c.esp + 0x108u;  // 0044C6B2 lea ecx, [esp+0x108]
    CallAt(c, 0x0011EB50, 0x0044C6BE);  // 0044C6B9 call 0x0011EB50
    c.edx = R32(0x921CBCu);  // 0044C6BE mov edx, [0x00921CBC]
    LoadSS(c, 0, R32(0x83EC9Cu));  // 0044C6C4 movss xmm0, dword ptr [0x0083EC9C]
    c.ecx = c.esp + 0xFCu;  // 0044C6CC lea ecx, [esp+0xFC]
    Push(c, c.ecx);  // 0044C6D3 push ecx
    Push(c, c.eax);  // 0044C6D4 push eax
    Push(c, c.ecx);  // 0044C6D5 push ecx
    c.ecx = R32(c.edx + 0x85Cu);  // 0044C6D6 mov ecx, [edx+0x85C]
    c.eax = c.esp;  // 0044C6DC mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0044C6DE mov [esp+0x1C], esp
    Push(c, 0x41FE40u);  // 0044C6E2 push 0x41FE40
    Push(c, 0x0u);  // 0044C6E7 push 0x00
    Push(c, 0x0u);  // 0044C6E9 push 0x00
    Push(c, 0x0u);  // 0044C6EB push 0x00
    Push(c, 0x0u);  // 0044C6ED push 0x00
    W8(c.esp + 0x1BCu, uint8_t(0x20u));  // 0044C6EF mov byte ptr [esp+0x1BC], 0x20
    W32(c.esp + 0x11Cu, c.xmm[0].u[0]);  // 0044C6F7 movss [esp+0x11C], xmm0
    W32(c.eax, c.ecx);  // 0044C700 mov [eax], ecx
    CallAt(c, 0x0045AC20, 0x0044C707);  // 0044C702 call 0x0045AC20
    c.esp = c.esp + 0x20u;  // 0044C707 add esp, 0x20
    c.ecx = c.esp + 0x104u;  // 0044C70A lea ecx, [esp+0x104]
    W8(c.esp + 0x19Cu, uint8_t(0x7u));  // 0044C711 mov byte ptr [esp+0x19C], 0x07
    CallAt(c, 0x0011D640, 0x0044C71E);  // 0044C719 call 0x0011D640
    goto loc_0044CE11;  // 0044C71E jmp 0x0044CE11
loc_0044C723:
    if (c.esi != 0x1C5A1E9u) goto loc_0044C865;  // 0044C729 jnz 0x0044C865
    LoadSS(c, 0, R32(0x83EB20u));  // 0044C72F movss xmm0, dword ptr [0x0083EB20]
    c.edx = c.esp + 0x40u;  // 0044C737 lea edx, [esp+0x40]
    Push(c, c.edx);  // 0044C73B push edx
    c.eax = c.esp + 0x80u;  // 0044C73C lea eax, [esp+0x80]
    Push(c, c.eax);  // 0044C743 push eax
    c.ecx = c.esp + 0x44u;  // 0044C744 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 0044C748 push ecx
    c.edx = c.esp + 0xF4u;  // 0044C749 lea edx, [esp+0xF4]
    Push(c, c.edx);  // 0044C750 push edx
    c.eax = c.esp + 0x138u;  // 0044C751 lea eax, [esp+0x138]
    Push(c, c.eax);  // 0044C758 push eax
    c.ecx = c.esp + 0x24u;  // 0044C759 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0044C75D push ecx
    Push(c, c.ecx);  // 0044C75E push ecx
    c.eax = c.esp;  // 0044C75F mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0044C761 mov [esp+0x34], esp
    Push(c, 0x171920u);  // 0044C765 push 0x171920
    Push(c, 0x0u);  // 0044C76A push 0x00
    Push(c, 0x0u);  // 0044C76C push 0x00
    c.esi = 0x1u;  // 0044C76E mov esi, 0x01
    W32(c.esp + 0x110u, c.xmm[0].u[0]);  // 0044C773 movss [esp+0x110], xmm0
    LoadSS(c, 0, R32(0x83EB58u));  // 0044C77C movss xmm0, dword ptr [0x0083EB58]
    Push(c, 0x0u);  // 0044C784 push 0x00
    c.ebx = 0xAu;  // 0044C786 mov ebx, 0x0A
    c.ebp = 0x180u;  // 0044C78B mov ebp, 0x180
    Push(c, 0x0u);  // 0044C790 push 0x00
    W32(c.esp + 0x70u, c.esi);  // 0044C792 mov [esp+0x70], esi
    W32(c.esp + 0xACu, c.ebx);  // 0044C796 mov [esp+0xAC], ebx
    W32(c.esp + 0x6Cu, c.ebp);  // 0044C79D mov [esp+0x6C], ebp
    W32(c.esp + 0x158u, c.xmm[0].u[0]);  // 0044C7A1 movss [esp+0x158], xmm0
    W32(c.esp + 0x40u, c.esi);  // 0044C7AA mov [esp+0x40], esi
    W32(c.eax, c.edi);  // 0044C7AE mov [eax], edi
    CallAt(c, 0x0045B8F0, 0x0044C7B5);  // 0044C7B0 call 0x0045B8F0
    Push(c, 0x3E800000u);  // 0044C7B5 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x0044C7BF);  // 0044C7BA call 0x0011E4F0
    c.esp = c.esp + 0x34u;  // 0044C7BF add esp, 0x34
    LoadSS(c, 0, R32(0x83EB20u));  // 0044C7C2 movss xmm0, dword ptr [0x0083EB20]
    c.edx = c.esp + 0x10u;  // 0044C7CA lea edx, [esp+0x10]
    Push(c, c.edx);  // 0044C7CE push edx
    c.eax = c.esp + 0x40u;  // 0044C7CF lea eax, [esp+0x40]
    Push(c, c.eax);  // 0044C7D3 push eax
    c.ecx = c.esp + 0x84u;  // 0044C7D4 lea ecx, [esp+0x84]
    Push(c, c.ecx);  // 0044C7DB push ecx
    c.edx = c.esp + 0x11Cu;  // 0044C7DC lea edx, [esp+0x11C]
    Push(c, c.edx);  // 0044C7E3 push edx
    c.eax = c.esp + 0x108u;  // 0044C7E4 lea eax, [esp+0x108]
    Push(c, c.eax);  // 0044C7EB push eax
    Push(c, 0x922EBCu);  // 0044C7EC push 0x922EBC
    Push(c, c.ecx);  // 0044C7F1 push ecx
    c.eax = c.esp;  // 0044C7F2 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0044C7F4 mov [esp+0x34], esp
    Push(c, 0x171920u);  // 0044C7F8 push 0x171920
    Push(c, 0x0u);  // 0044C7FD push 0x00
    Push(c, 0x0u);  // 0044C7FF push 0x00
    W32(c.esp + 0x138u, c.xmm[0].u[0]);  // 0044C801 movss [esp+0x138], xmm0
    LoadSS(c, 0, R32(0x83EC24u));  // 0044C80A movss xmm0, dword ptr [0x0083EC24]
    Push(c, 0x0u);  // 0044C812 push 0x00
    Push(c, 0x0u);  // 0044C814 push 0x00
    W32(c.esp + 0x40u, c.esi);  // 0044C816 mov [esp+0x40], esi
    W32(c.esp + 0x6Cu, c.ebx);  // 0044C81A mov [esp+0x6C], ebx
    W32(c.esp + 0xACu, c.ebp);  // 0044C81E mov [esp+0xAC], ebp
    W32(c.esp + 0x128u, c.xmm[0].u[0]);  // 0044C825 movss [esp+0x128], xmm0
    W32(c.eax, c.edi);  // 0044C82E mov [eax], edi
    CallAt(c, 0x0045B8F0, 0x0044C835);  // 0044C830 call 0x0045B8F0
    c.eax = R32(0x921CBCu);  // 0044C835 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x30u;  // 0044C83A add esp, 0x30
    if (c.eax != 0) {  // 0044C83F jz 0x0044C846
        c.eax = c.eax + 0x4u;  // 0044C841 add eax, 0x04
        goto loc_0044C848;  // 0044C844 jmp 0x0044C848
    }
    c.eax = 0u;  // 0044C846 xor eax, eax
loc_0044C848:
    c.edx = R32(c.eax);  // 0044C848 mov edx, [eax]
    c.ecx = c.esp + 0x1A4u;  // 0044C84A lea ecx, [esp+0x1A4]
    Push(c, c.ecx);  // 0044C851 push ecx
    Push(c, c.ecx);  // 0044C852 push ecx
    c.ecx = c.esp;  // 0044C853 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0044C855 mov [esp+0x20], esp
    W32(c.ecx, c.edx);  // 0044C859 mov [ecx], edx
    Push(c, 0x44AE50u);  // 0044C85B push 0x44AE50
    goto loc_0044CE01;  // 0044C860 jmp 0x0044CE01
loc_0044C865:
    if (c.esi != 0xDB97D006u) goto loc_0044C920;  // 0044C86B jnz 0x0044C920
    c.eax = R32(0x921CBCu);  // 0044C871 mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 0044C878 jz 0x0044C87F
        c.eax = c.eax + 0x4u;  // 0044C87A add eax, 0x04
        goto loc_0044C881;  // 0044C87D jmp 0x0044C881
    }
    c.eax = 0u;  // 0044C87F xor eax, eax
loc_0044C881:
    c.eax = R32(c.eax);  // 0044C881 mov eax, [eax]
    Push(c, 0x1EAF56Bu);  // 0044C883 push 0x1EAF56B
    Push(c, c.eax);  // 0044C888 push eax
    CallAt(c, R32(0x9221A4u), 0x0044C88F);  // 0044C889 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0044C88F add esp, 0x08
    Push(c, 0x82DDA8u);  // 0044C892 push 0x82DDA8
    c.ecx = c.esp + 0x6Cu;  // 0044C897 lea ecx, [esp+0x6C]
    CallAt(c, 0x0011EB50, 0x0044C8A0);  // 0044C89B call 0x0011EB50
    Push(c, 0x7F8154u);  // 0044C8A0 push 0x7F8154
    c.ecx = c.esp + 0x9Cu;  // 0044C8A5 lea ecx, [esp+0x9C]
    W8(c.esp + 0x1A0u, uint8_t(0x21u));  // 0044C8AC mov byte ptr [esp+0x1A0], 0x21
    CallAt(c, 0x0011EB50, 0x0044C8B9);  // 0044C8B4 call 0x0011EB50
    c.eax = c.esp + 0x68u;  // 0044C8B9 lea eax, [esp+0x68]
    Push(c, c.eax);  // 0044C8BD push eax
    c.ecx = c.esp + 0x9Cu;  // 0044C8BE lea ecx, [esp+0x9C]
    Push(c, c.ecx);  // 0044C8C5 push ecx
    c.edx = c.esp + 0x128u;  // 0044C8C6 lea edx, [esp+0x128]
    Push(c, c.edx);  // 0044C8CD push edx
    W8(c.esp + 0x1A8u, uint8_t(0x22u));  // 0044C8CE mov byte ptr [esp+0x1A8], 0x22
    CallAt(c, 0x0011A310, 0x0044C8DB);  // 0044C8D6 call 0x0011A310
    c.esp = c.esp + 0xCu;  // 0044C8DB add esp, 0x0C
    c.ecx = c.esp + 0x98u;  // 0044C8DE lea ecx, [esp+0x98]
    W8(c.esp + 0x19Cu, uint8_t(0x21u));  // 0044C8E5 mov byte ptr [esp+0x19C], 0x21
    CallAt(c, 0x0011D640, 0x0044C8F2);  // 0044C8ED call 0x0011D640
    c.ecx = c.esp + 0x68u;  // 0044C8F2 lea ecx, [esp+0x68]
    W8(c.esp + 0x19Cu, uint8_t(0x7u));  // 0044C8F6 mov byte ptr [esp+0x19C], 0x07
    CallAt(c, 0x0011D640, 0x0044C903);  // 0044C8FE call 0x0011D640
    c.ecx = R32(0x921CD0u);  // 0044C903 mov ecx, [0x00921CD0]
    c.eax = c.esp + 0x120u;  // 0044C909 lea eax, [esp+0x120]
    Push(c, c.eax);  // 0044C910 push eax
    Push(c, c.ecx);  // 0044C911 push ecx
    CallAt(c, R32(0x922618u), 0x0044C918);  // 0044C912 call [0x00922618]
    c.esp = c.esp + 0x8u;  // 0044C918 add esp, 0x08
    goto loc_0044CE11;  // 0044C91B jmp 0x0044CE11
loc_0044C920:
    if (c.esi == 0xB695283Cu) {  // 0044C926 jnz 0x0044CA59
        Push(c, c.ecx);  // 0044C92C push ecx
        c.eax = c.esp;  // 0044C92D mov eax, esp
        W32(c.esp + 0x1Cu, c.esp);  // 0044C92F mov [esp+0x1C], esp
        Push(c, 0x41D160u);  // 0044C933 push 0x41D160
        c.esi = 0u;  // 0044C938 xor esi, esi
        Push(c, c.esi);  // 0044C93A push esi
        Push(c, c.esi);  // 0044C93B push esi
        Push(c, c.esi);  // 0044C93C push esi
        Push(c, c.esi);  // 0044C93D push esi
        W32(c.eax, c.edi);  // 0044C93E mov [eax], edi
        CallAt(c, 0x0011A910, 0x0044C945);  // 0044C940 call 0x0011A910
        c.esp = c.esp + 0x14u;  // 0044C945 add esp, 0x14
        c.eax = c.esp;  // 0044C948 mov eax, esp
        W32(c.esp + 0x1Cu, c.esp);  // 0044C94A mov [esp+0x1C], esp
        Push(c, 0x41D290u);  // 0044C94E push 0x41D290
        Push(c, c.esi);  // 0044C953 push esi
        Push(c, c.esi);  // 0044C954 push esi
        Push(c, c.esi);  // 0044C955 push esi
        Push(c, c.esi);  // 0044C956 push esi
        W32(c.eax, c.edi);  // 0044C957 mov [eax], edi
        CallAt(c, 0x0011A910, 0x0044C95E);  // 0044C959 call 0x0011A910
        c.esp = c.esp + 0x18u;  // 0044C95E add esp, 0x18
        W32(c.esp + 0x80u, c.esi);  // 0044C961 mov [esp+0x80], esi
        W32(c.esp + 0x84u, c.esi);  // 0044C968 mov [esp+0x84], esi
        W32(c.esp + 0x88u, c.esi);  // 0044C96F mov [esp+0x88], esi
        Push(c, 0x7F813Cu);  // 0044C976 push 0x7F813C
        c.ecx = c.esp + 0x64u;  // 0044C97B lea ecx, [esp+0x64]
        W8(c.esp + 0x1A0u, uint8_t(0x23u));  // 0044C97F mov byte ptr [esp+0x1A0], 0x23
        CallAt(c, 0x0011EB50, 0x0044C98C);  // 0044C987 call 0x0011EB50
        Push(c, c.esi);  // 0044C98C push esi
        c.edx = c.esp + 0x84u;  // 0044C98D lea edx, [esp+0x84]
        Push(c, c.edx);  // 0044C994 push edx
        c.eax = 0xD786B4Cu;  // 0044C995 mov eax, 0xD786B4C
        Push(c, c.eax);  // 0044C99A push eax
        c.eax = c.esp + 0x6Cu;  // 0044C99B lea eax, [esp+0x6C]
        Push(c, c.eax);  // 0044C99F push eax
        W8(c.esp + 0x1ACu, uint8_t(0x24u));  // 0044C9A0 mov byte ptr [esp+0x1AC], 0x24
        CallAt(c, 0x0011F5D0, 0x0044C9AD);  // 0044C9A8 call 0x0011F5D0
        c.esp = c.esp + 0x10u;  // 0044C9AD add esp, 0x10
        c.ecx = c.esp + 0x60u;  // 0044C9B0 lea ecx, [esp+0x60]
        W8(c.esp + 0x19Cu, uint8_t(0x23u));  // 0044C9B4 mov byte ptr [esp+0x19C], 0x23
        CallAt(c, 0x0011D640, 0x0044C9C1);  // 0044C9BC call 0x0011D640
        c.esp = c.esp - 0xCu;  // 0044C9C1 sub esp, 0x0C
        c.edx = c.esp + 0x8Cu;  // 0044C9C4 lea edx, [esp+0x8C]
        c.ecx = c.esp;  // 0044C9CB mov ecx, esp
        W32(c.esp + 0x24u, c.esp);  // 0044C9CD mov [esp+0x24], esp
        Push(c, c.edx);  // 0044C9D1 push edx
        CallAt(c, 0x0045CB50, 0x0044C9D7);  // 0044C9D2 call 0x0045CB50
        Push(c, c.ecx);  // 0044C9D7 push ecx
        c.eax = c.esp;  // 0044C9D8 mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 0044C9DA mov [esp+0x28], esp
        W32(c.eax, c.edi);  // 0044C9DE mov [eax], edi
        CallAt(c, 0x0043FBD0, 0x0044C9E5);  // 0044C9E0 call 0x0043FBD0
        LoadSS(c, 0, R32(0x83EC9Cu));  // 0044C9E5 movss xmm0, dword ptr [0x0083EC9C]
        c.esp = c.esp + 0x10u;  // 0044C9ED add esp, 0x10
        c.eax = c.esp + 0x100u;  // 0044C9F0 lea eax, [esp+0x100]
        Push(c, c.eax);  // 0044C9F7 push eax
        c.ecx = c.esp + 0x11Cu;  // 0044C9F8 lea ecx, [esp+0x11C]
        Push(c, c.ecx);  // 0044C9FF push ecx
        Push(c, c.ecx);  // 0044CA00 push ecx
        c.eax = c.esp;  // 0044CA01 mov eax, esp
        W32(c.esp + 0x24u, c.esp);  // 0044CA03 mov [esp+0x24], esp
        Push(c, 0x43D4F0u);  // 0044CA07 push 0x43D4F0
        Push(c, c.esi);  // 0044CA0C push esi
        Push(c, c.esi);  // 0044CA0D push esi
        W32(c.esp + 0x118u, c.xmm[0].u[0]);  // 0044CA0E movss [esp+0x118], xmm0
        LoadSS(c, 0, R32(0x83EBA8u));  // 0044CA17 movss xmm0, dword ptr [0x0083EBA8]
        Push(c, c.esi);  // 0044CA1F push esi
        Push(c, c.esi);  // 0044CA20 push esi
        W32(c.esp + 0x138u, c.xmm[0].u[0]);  // 0044CA21 movss [esp+0x138], xmm0
        W32(c.eax, c.edi);  // 0044CA2A mov [eax], edi
        CallAt(c, 0x0045A8C0, 0x0044CA31);  // 0044CA2C call 0x0045A8C0
        c.eax = R32(c.esp + 0xA0u);  // 0044CA31 mov eax, [esp+0xA0]
        c.esp = c.esp + 0x20u;  // 0044CA38 add esp, 0x20
        ua = c.eax; ub = c.esi;
        W8(c.esp + 0x19Cu, uint8_t(0x7u));  // 0044CA3D mov byte ptr [esp+0x19C], 0x07
        if (ua == ub) goto loc_0044CE11;  // 0044CA45 jz 0x0044CE11
        Push(c, c.eax);  // 0044CA4B push eax
        CallAt(c, 0x002F5E10, 0x0044CA51);  // 0044CA4C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0044CA51 add esp, 0x04
        goto loc_0044CE11;  // 0044CA54 jmp 0x0044CE11
    }
    if (c.esi != 0x4C7F15C8u) goto loc_0044CD20;  // 0044CA5F jnz 0x0044CD20
    Push(c, 0x24F76131u);  // 0044CA65 push 0x24F76131
    Push(c, c.edi);  // 0044CA6A push edi
    CallAt(c, R32(0x9221A4u), 0x0044CA71);  // 0044CA6B call [0x009221A4]
    Push(c, 0x40A00000u);  // 0044CA71 push 0x40A00000
    Push(c, 0x0u);  // 0044CA76 push 0x00
    Push(c, c.edi);  // 0044CA78 push edi
    CallAt(c, R32(0x922890u), 0x0044CA7F);  // 0044CA79 call [0x00922890]
    Push(c, 0x946D4A3Cu);  // 0044CA7F push 0x946D4A3C
    Push(c, c.edi);  // 0044CA84 push edi
    CallAt(c, R32(0x9221A4u), 0x0044CA8B);  // 0044CA85 call [0x009221A4]
    c.esp = c.esp + 0x1Cu;  // 0044CA8B add esp, 0x1C
    Push(c, 0x7F8124u);  // 0044CA8E push 0x7F8124
    c.ecx = c.esp + 0x48u;  // 0044CA93 lea ecx, [esp+0x48]
    CallAt(c, 0x0011EB50, 0x0044CA9C);  // 0044CA97 call 0x0011EB50
    Push(c, 0x0u);  // 0044CA9C push 0x00
    c.eax = 0xD786B4Cu;  // 0044CA9E mov eax, 0xD786B4C
    Push(c, c.eax);  // 0044CAA3 push eax
    c.edx = c.esp + 0x4Cu;  // 0044CAA4 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 0044CAA8 push edx
    c.eax = c.esp + 0xE8u;  // 0044CAA9 lea eax, [esp+0xE8]
    Push(c, c.eax);  // 0044CAB0 push eax
    W8(c.esp + 0x1ACu, uint8_t(0x25u));  // 0044CAB1 mov byte ptr [esp+0x1AC], 0x25
    CallAt(c, 0x0011A2E0, 0x0044CABE);  // 0044CAB9 call 0x0011A2E0
    c.esp = c.esp + 0x10u;  // 0044CABE add esp, 0x10
    c.ecx = c.esp + 0x44u;  // 0044CAC1 lea ecx, [esp+0x44]
    W8(c.esp + 0x19Cu, uint8_t(0x7u));  // 0044CAC5 mov byte ptr [esp+0x19C], 0x07
    CallAt(c, 0x0011D640, 0x0044CAD2);  // 0044CACD call 0x0011D640
    c.eax = 0xE2A210CFu;  // 0044CAD2 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0044CAD7 push eax
    Push(c, c.ecx);  // 0044CAD8 push ecx
    c.ecx = R32(c.esp + 0xE4u);  // 0044CAD9 mov ecx, [esp+0xE4]
    c.eax = c.esp;  // 0044CAE0 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0044CAE2 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 0044CAE6 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0044CAED);  // 0044CAE8 call 0x0011E570
    c.eax = R32(0x921CBCu);  // 0044CAED mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0044CAF2 add esp, 0x08
    if (c.eax != 0) {  // 0044CAF7 jz 0x0044CAFE
        c.eax = c.eax + 0x4u;  // 0044CAF9 add eax, 0x04
        goto loc_0044CB00;  // 0044CAFC jmp 0x0044CB00
    }
    c.eax = 0u;  // 0044CAFE xor eax, eax
loc_0044CB00:
    LoadSS(c, 0, R32(0x7F8120u));  // 0044CB00 movss xmm0, dword ptr [0x007F8120]
    LoadSS(c, 1, R32(0x7F811Cu));  // 0044CB08 movss xmm1, dword ptr [0x007F811C]
    c.edx = c.esp + 0x13Cu;  // 0044CB10 lea edx, [esp+0x13C]
    Push(c, c.edx);  // 0044CB17 push edx
    c.edx = R32(c.eax);  // 0044CB18 mov edx, [eax]
    c.ecx = c.esp + 0x134u;  // 0044CB1A lea ecx, [esp+0x134]
    Push(c, c.ecx);  // 0044CB21 push ecx
    Push(c, 0x922EC4u);  // 0044CB22 push 0x922EC4
    Push(c, 0x922EC4u);  // 0044CB27 push 0x922EC4
    Push(c, 0x922E84u);  // 0044CB2C push 0x922E84
    Push(c, c.ecx);  // 0044CB31 push ecx
    c.ecx = c.esp;  // 0044CB32 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0044CB34 mov [esp+0x30], esp
    Push(c, 0x437750u);  // 0044CB38 push 0x437750
    Push(c, 0x0u);  // 0044CB3D push 0x00
    W32(c.esp + 0x15Cu, c.xmm[0].u[0]);  // 0044CB3F movss [esp+0x15C], xmm0
    LoadSS(c, 0, R32(0x7E5C14u));  // 0044CB48 movss xmm0, dword ptr [0x007E5C14]
    Push(c, 0x0u);  // 0044CB50 push 0x00
    W32(c.esp + 0x164u, c.xmm[0].u[0]);  // 0044CB52 movss [esp+0x164], xmm0
    c.xmm[0] = X86Xmm{};  // 0044CB5B xorps xmm0, xmm0
    W32(c.esp + 0x154u, c.xmm[1].u[0]);  // 0044CB5E movss [esp+0x154], xmm1
    LoadSS(c, 1, R32(0x7F8118u));  // 0044CB67 movss xmm1, dword ptr [0x007F8118]
    Push(c, 0x0u);  // 0044CB6F push 0x00
    Push(c, 0x0u);  // 0044CB71 push 0x00
    W32(c.esp + 0x170u, c.xmm[0].u[0]);  // 0044CB73 movss [esp+0x170], xmm0
    W32(c.esp + 0x160u, c.xmm[1].u[0]);  // 0044CB7C movss [esp+0x160], xmm1
    W32(c.esp + 0x164u, c.xmm[0].u[0]);  // 0044CB85 movss [esp+0x164], xmm0
    W32(c.ecx, c.edx);  // 0044CB8E mov [ecx], edx
    CallAt(c, 0x0045B970, 0x0044CB95);  // 0044CB90 call 0x0045B970
    c.ecx = R32(0x921CBCu);  // 0044CB95 mov ecx, [0x00921CBC]
    c.esp = c.esp + 0x2Cu;  // 0044CB9B add esp, 0x2C
    if (c.ecx != 0) {  // 0044CBA0 jz 0x0044CBA7
        c.ecx = c.ecx + 0x4u;  // 0044CBA2 add ecx, 0x04
        goto loc_0044CBA9;  // 0044CBA5 jmp 0x0044CBA9
    }
    c.ecx = 0u;  // 0044CBA7 xor ecx, ecx
loc_0044CBA9:
    LoadSS(c, 0, R32(0x7F4DC8u));  // 0044CBA9 movss xmm0, dword ptr [0x007F4DC8]
    Push(c, c.ecx);  // 0044CBB1 push ecx
    c.eax = c.esp;  // 0044CBB2 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0044CBB4 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 0044CBB8 push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 0044CBB9 movss [eax], xmm0
    c.ecx = R32(c.ecx);  // 0044CBBD mov ecx, [ecx]
    c.eax = c.esp;  // 0044CBBF mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0044CBC1 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 0044CBC5 mov [eax], ecx
    CallAt(c, 0x0041BE80, 0x0044CBCC);  // 0044CBC7 call 0x0041BE80
    Push(c, 0x41200000u);  // 0044CBCC push 0x41200000
    Push(c, c.edi);  // 0044CBD1 push edi
    CallAt(c, R32(0x922894u), 0x0044CBD8);  // 0044CBD2 call [0x00922894]
    c.eax = R32(0x921CBCu);  // 0044CBD8 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x10u;  // 0044CBDD add esp, 0x10
    if (c.eax != 0) {  // 0044CBE2 jz 0x0044CBE9
        c.eax = c.eax + 0x4u;  // 0044CBE4 add eax, 0x04
        goto loc_0044CBEB;  // 0044CBE7 jmp 0x0044CBEB
    }
    c.eax = 0u;  // 0044CBE9 xor eax, eax
loc_0044CBEB:
    c.eax = R32(c.eax);  // 0044CBEB mov eax, [eax]
    Push(c, 0x4E7DAD4Eu);  // 0044CBED push 0x4E7DAD4E
    Push(c, c.eax);  // 0044CBF2 push eax
    CallAt(c, R32(0x9221A4u), 0x0044CBF9);  // 0044CBF3 call [0x009221A4]
    Push(c, 0x7CFBE451u);  // 0044CBF9 push 0x7CFBE451
    Push(c, c.edi);  // 0044CBFE push edi
    CallAt(c, R32(0x9221A4u), 0x0044CC05);  // 0044CBFF call [0x009221A4]
    c.esi = R32(0x921CBCu);  // 0044CC05 mov esi, [0x00921CBC]
    c.esp = c.esp + 0x10u;  // 0044CC0B add esp, 0x10
    if (c.esi != 0) {  // 0044CC10 jz 0x0044CC17
        c.esi = c.esi + 0x4u;  // 0044CC12 add esi, 0x04
        goto loc_0044CC19;  // 0044CC15 jmp 0x0044CC19
    }
    c.esi = 0u;  // 0044CC17 xor esi, esi
loc_0044CC19:
    LoadSS(c, 0, R32(0x83EB20u));  // 0044CC19 movss xmm0, dword ptr [0x0083EB20]
    W8(c.esp + 0xBCu, uint8_t(0x1u));  // 0044CC21 mov byte ptr [esp+0xBC], 0x01
    c.edx = R32(c.esp + 0xBCu);  // 0044CC29 mov edx, [esp+0xBC]
    Push(c, c.edx);  // 0044CC30 push edx
    W8(c.esp + 0xC4u, uint8_t(0x0u));  // 0044CC31 mov byte ptr [esp+0xC4], 0x00
    c.eax = R32(c.esp + 0xC4u);  // 0044CC39 mov eax, [esp+0xC4]
    Push(c, c.eax);  // 0044CC40 push eax
    Push(c, c.ecx);  // 0044CC41 push ecx
    W32(c.esp + 0x24u, c.esp);  // 0044CC42 mov [esp+0x24], esp
    c.eax = c.esp;  // 0044CC46 mov eax, esp
    Push(c, c.ecx);  // 0044CC48 push ecx
    c.ecx = c.esp;  // 0044CC49 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0044CC4B mov [esp+0x28], esp
    Push(c, 0x7F4F38u);  // 0044CC4F push 0x7F4F38
    W32(c.eax, c.xmm[0].u[0]);  // 0044CC54 movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x0044CC5D);  // 0044CC58 call 0x0011EB50
    Push(c, c.ecx);  // 0044CC5D push ecx
    c.eax = c.esp;  // 0044CC5E mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0044CC60 mov [esp+0x24], esp
    W32(c.eax, 0x2710u);  // 0044CC64 mov dword ptr [eax], 0x2710
    c.ecx = R32(0x922EA4u);  // 0044CC6A mov ecx, [0x00922EA4]
    Push(c, c.ecx);  // 0044CC70 push ecx
    Push(c, c.ecx);  // 0044CC71 push ecx
    c.ecx = c.esp;  // 0044CC72 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0044CC74 mov [esp+0x2C], esp
    Push(c, 0x7F8100u);  // 0044CC78 push 0x7F8100
    W8(c.esp + 0x1BCu, uint8_t(0x26u));  // 0044CC7D mov byte ptr [esp+0x1BC], 0x26
    CallAt(c, 0x0011EB50, 0x0044CC8A);  // 0044CC85 call 0x0011EB50
    c.edx = R32(c.esi);  // 0044CC8A mov edx, [esi]
    c.eax = 0x229C91ACu;  // 0044CC8C mov eax, 0x229C91AC
    Push(c, c.eax);  // 0044CC91 push eax
    Push(c, c.ecx);  // 0044CC92 push ecx
    c.eax = c.esp;  // 0044CC93 mov eax, esp
    W32(c.eax, c.edx);  // 0044CC95 mov [eax], edx
    c.eax = c.esp + 0xECu;  // 0044CC97 lea eax, [esp+0xEC]
    W32(c.esp + 0x3Cu, c.esp);  // 0044CC9E mov [esp+0x3C], esp
    Push(c, c.eax);  // 0044CCA2 push eax
    W8(c.esp + 0x1C4u, uint8_t(0x7u));  // 0044CCA3 mov byte ptr [esp+0x1C4], 0x07
    CallAt(c, 0x0044E120, 0x0044CCB0);  // 0044CCAB call 0x0044E120
    c.esp = c.esp + 0x28u;  // 0044CCB0 add esp, 0x28
    c.eax = 0x3F07B70Au;  // 0044CCB3 mov eax, 0x3F07B70A
    Push(c, c.eax);  // 0044CCB8 push eax
    Push(c, c.ecx);  // 0044CCB9 push ecx
    c.ecx = R32(c.esp + 0xD0u);  // 0044CCBA mov ecx, [esp+0xD0]
    c.eax = c.esp;  // 0044CCC1 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0044CCC3 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 0044CCC7 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0044CCCE);  // 0044CCC9 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0044CCCE add esp, 0x08
    c.edx = c.esp + 0x10u;  // 0044CCD1 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0044CCD5 push edx
    c.ecx = c.esp + 0x1A8u;  // 0044CCD6 lea ecx, [esp+0x1A8]
    W32(c.esp + 0x14u, 0x1F4u);  // 0044CCDD mov dword ptr [esp+0x14], 0x1F4
    CallAt(c, 0x00119F80, 0x0044CCEA);  // 0044CCE5 call 0x00119F80
    c.eax = c.esp + 0x170u;  // 0044CCEA lea eax, [esp+0x170]
    Push(c, c.eax);  // 0044CCF1 push eax
    c.ecx = c.esp + 0x1A8u;  // 0044CCF2 lea ecx, [esp+0x1A8]
    CallAt(c, 0x00119DA0, 0x0044CCFE);  // 0044CCF9 call 0x00119DA0
    Push(c, 0x0u);  // 0044CCFE push 0x00
    Push(c, 0x44FA0000u);  // 0044CD00 push 0x44FA0000
    Push(c, 0x461C4000u);  // 0044CD05 push 0x461C4000
    Push(c, c.eax);  // 0044CD0A push eax
    CallAt(c, R32(0x922428u), 0x0044CD11);  // 0044CD0B call [0x00922428]
    Push(c, c.edi);  // 0044CD11 push edi
    CallAt(c, R32(0x9228D0u), 0x0044CD18);  // 0044CD12 call [0x009228D0]
    c.esp = c.esp + 0x14u;  // 0044CD18 add esp, 0x14
    goto loc_0044CE11;  // 0044CD1B jmp 0x0044CE11
loc_0044CD20:
    if (c.esi != 0xE04BBBA8u) goto loc_0044CE11;  // 0044CD26 jnz 0x0044CE11
    c.ecx = c.esp + 0x188u;  // 0044CD2C lea ecx, [esp+0x188]
    Push(c, c.ecx);  // 0044CD33 push ecx
    c.ecx = 0x921CD0u;  // 0044CD34 mov ecx, 0x921CD0
    CallAt(c, 0x00119DA0, 0x0044CD3E);  // 0044CD39 call 0x00119DA0
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 0044CD3E movss xmm0, dword ptr [eax+0x04]
    LoadSS(c, 1, R32(0x7E5BF0u));  // 0044CD43 movss xmm1, dword ptr [0x007E5BF0]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0044CD4E jbe 0x0044CDD9
        Push(c, 0x40A00000u);  // 0044CD54 push 0x40A00000
        Push(c, 0x0u);  // 0044CD59 push 0x00
        Push(c, c.edi);  // 0044CD5B push edi
        CallAt(c, R32(0x922890u), 0x0044CD62);  // 0044CD5C call [0x00922890]
        Push(c, 0x946D4A3Cu);  // 0044CD62 push 0x946D4A3C
        Push(c, c.edi);  // 0044CD67 push edi
        CallAt(c, R32(0x9221A4u), 0x0044CD6E);  // 0044CD68 call [0x009221A4]
        c.esp = c.esp + 0x14u;  // 0044CD6E add esp, 0x14
        Push(c, 0x7F8124u);  // 0044CD71 push 0x7F8124
        c.ecx = c.esp + 0x34u;  // 0044CD76 lea ecx, [esp+0x34]
        CallAt(c, 0x0011EB50, 0x0044CD7F);  // 0044CD7A call 0x0011EB50
        Push(c, 0x0u);  // 0044CD7F push 0x00
        c.eax = 0xD786B4Cu;  // 0044CD81 mov eax, 0xD786B4C
        Push(c, c.eax);  // 0044CD86 push eax
        c.edx = c.esp + 0x38u;  // 0044CD87 lea edx, [esp+0x38]
        Push(c, c.edx);  // 0044CD8B push edx
        c.eax = c.esp + 0x54u;  // 0044CD8C lea eax, [esp+0x54]
        Push(c, c.eax);  // 0044CD90 push eax
        W8(c.esp + 0x1ACu, uint8_t(0x27u));  // 0044CD91 mov byte ptr [esp+0x1AC], 0x27
        CallAt(c, 0x0011A2E0, 0x0044CD9E);  // 0044CD99 call 0x0011A2E0
        c.esp = c.esp + 0x10u;  // 0044CD9E add esp, 0x10
        c.ecx = c.esp + 0x30u;  // 0044CDA1 lea ecx, [esp+0x30]
        W8(c.esp + 0x19Cu, uint8_t(0x7u));  // 0044CDA5 mov byte ptr [esp+0x19C], 0x07
        CallAt(c, 0x0011D640, 0x0044CDB2);  // 0044CDAD call 0x0011D640
        c.eax = 0xE2A210CFu;  // 0044CDB2 mov eax, 0xE2A210CF
        Push(c, c.eax);  // 0044CDB7 push eax
        Push(c, c.ecx);  // 0044CDB8 push ecx
        c.ecx = R32(c.esp + 0x50u);  // 0044CDB9 mov ecx, [esp+0x50]
        c.eax = c.esp;  // 0044CDBD mov eax, esp
        W32(c.esp + 0x20u, c.esp);  // 0044CDBF mov [esp+0x20], esp
        W32(c.eax, c.ecx);  // 0044CDC3 mov [eax], ecx
        CallAt(c, 0x0011E570, 0x0044CDCA);  // 0044CDC5 call 0x0011E570
        Push(c, 0x41200000u);  // 0044CDCA push 0x41200000
        Push(c, c.edi);  // 0044CDCF push edi
        CallAt(c, R32(0x922894u), 0x0044CDD6);  // 0044CDD0 call [0x00922894]
        c.esp = c.esp + 0x10u;  // 0044CDD6 add esp, 0x10
    }
    c.eax = R32(0x921CBCu);  // 0044CDD9 mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 0044CDE0 jz 0x0044CDE7
        c.ecx = c.eax + 0x4u;  // 0044CDE2 lea ecx, [eax+0x04]
        goto loc_0044CDE9;  // 0044CDE5 jmp 0x0044CDE9
    }
    c.ecx = 0u;  // 0044CDE7 xor ecx, ecx
loc_0044CDE9:
    c.edx = c.esp + 0x1A4u;  // 0044CDE9 lea edx, [esp+0x1A4]
    Push(c, c.edx);  // 0044CDF0 push edx
    Push(c, c.ecx);  // 0044CDF1 push ecx
    c.ecx = R32(c.ecx);  // 0044CDF2 mov ecx, [ecx]
    c.eax = c.esp;  // 0044CDF4 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0044CDF6 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 0044CDFA mov [eax], ecx
    Push(c, 0x443270u);  // 0044CDFC push 0x443270
loc_0044CE01:
    Push(c, 0x0u);  // 0044CE01 push 0x00
    Push(c, 0x0u);  // 0044CE03 push 0x00
    Push(c, 0x0u);  // 0044CE05 push 0x00
    Push(c, 0x0u);  // 0044CE07 push 0x00
    CallAt(c, 0x0045A6D0, 0x0044CE0E);  // 0044CE09 call 0x0045A6D0
loc_0044CE0E:
    c.esp = c.esp + 0x1Cu;  // 0044CE0E add esp, 0x1C
loc_0044CE11:
    c.eax = R32(c.esp + 0x1Cu);  // 0044CE11 mov eax, [esp+0x1C]
    c.esi = R32(c.esp + 0x2Cu);  // 0044CE15 mov esi, [esp+0x2C]
    c.eax = c.eax + 1u;  // 0044CE19 inc eax
    c.edx = 0u;  // 0044CE1A xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.esi)) ? 1u : 0u);  // 0044CE1E setl dl
    W32(c.esp + 0x1Cu, c.eax);  // 0044CE21 mov [esp+0x1C], eax
    c.eax = c.edx;  // 0044CE25 mov eax, edx
    if (c.eax != 0) goto loc_0044B7D0;  // 0044CE29 jnz 0x0044B7D0
    c.esi = c.esi | 0xFFFFFFFFu;  // 0044CE2F or esi, 0xFFFFFFFF
    Push(c, 0x10u);  // 0044CE32 push 0x10
    CallAt(c, R32(0x922928u), 0x0044CE3A);  // 0044CE34 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0044CE3A add esp, 0x04
    if (c.eax == 0) goto loc_0044CF42;  // 0044CE3F jz 0x0044CF42
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x1ACu)));  // 0044CE45 mov cl, byte ptr [esp+0x1AC]
    W32(c.eax, 0x7F4ADCu);  // 0044CE4C mov dword ptr [eax], 0x7F4ADC
    W32(c.eax + 0x4u, 0x4269C0u);  // 0044CE52 mov dword ptr [eax+0x04], 0x4269C0
    W32(c.eax + 0x8u, c.edi);  // 0044CE59 mov [eax+0x08], edi
    W8(c.eax + 0xCu, uint8_t((c.ecx & 0xFF)));  // 0044CE5C mov byte ptr [eax+0x0C], cl
    goto loc_0044CF44;  // 0044CE5F jmp 0x0044CF44
loc_0044CE64:
    Push(c, 0xA0B9EA60u);  // 0044CE64 push 0xA0B9EA60
    Push(c, c.edi);  // 0044CE69 push edi
    CallAt(c, R32(0x9221A4u), 0x0044CE70);  // 0044CE6A call [0x009221A4]
    c.eax = R32(c.esp + 0x6Cu);  // 0044CE70 mov eax, [esp+0x6C]
    Push(c, 0x1u);  // 0044CE74 push 0x01
    Push(c, 0xA2253FFDu);  // 0044CE76 push 0xA2253FFD
    Push(c, c.eax);  // 0044CE7B push eax
    CallAt(c, R32(0x92297Cu), 0x0044CE82);  // 0044CE7C call [0x0092297C]
    c.esp = c.esp + 0x14u;  // 0044CE82 add esp, 0x14
    Push(c, 0x82DDA8u);  // 0044CE85 push 0x82DDA8
    c.ecx = c.esp + 0x34u;  // 0044CE8A lea ecx, [esp+0x34]
    CallAt(c, 0x0011EB50, 0x0044CE93);  // 0044CE8E call 0x0011EB50
    ua = c.ebx; ub = R32(c.esp + 0x2Cu);
    W8(c.esp + 0x19Cu, uint8_t(0xAu));  // 0044CE97 mov byte ptr [esp+0x19C], 0x0A
    if (ua >= ub) {  // 0044CE9F jb 0x0044CEB2
        c.ecx = c.ebx + 0x4u;  // 0044CEA1 lea ecx, [ebx+0x04]
        Push(c, c.ecx);  // 0044CEA4 push ecx
        c.edx = c.ebx + 0x1u;  // 0044CEA5 lea edx, [ebx+0x01]
        Push(c, c.edx);  // 0044CEA8 push edx
        c.ecx = c.esp + 0x2Cu;  // 0044CEA9 lea ecx, [esp+0x2C]
        CallAt(c, 0x0045C4A0, 0x0044CEB2);  // 0044CEAD call 0x0045C4A0
    }
    c.esi = R32(c.esp + 0x24u);  // 0044CEB2 mov esi, [esp+0x24]
    c.eax = c.esp + 0x48u;  // 0044CEB6 lea eax, [esp+0x48]
    c.ebx = c.esi + c.ebx * 4;  // 0044CEBA lea ebx, [esi+ebx*4]
    Push(c, c.eax);  // 0044CEBD push eax
    c.ecx = c.ebx;  // 0044CEBE mov ecx, ebx
    CallAt(c, 0x00119BE0, 0x0044CEC5);  // 0044CEC0 call 0x00119BE0
    Push(c, 0x0u);  // 0044CEC5 push 0x00
    Push(c, 0x0u);  // 0044CEC7 push 0x00
    c.ecx = c.esp + 0x38u;  // 0044CEC9 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 0044CECD push ecx
    Push(c, c.eax);  // 0044CECE push eax
    W8(c.esp + 0x1ACu, uint8_t(0xBu));  // 0044CECF mov byte ptr [esp+0x1AC], 0x0B
    CallAt(c, R32(0x9221D0u), 0x0044CEDD);  // 0044CED7 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 0044CEDD add esp, 0x10
    c.ecx = c.esp + 0x48u;  // 0044CEE0 lea ecx, [esp+0x48]
    W32(c.esp + 0xA8u, c.eax);  // 0044CEE4 mov [esp+0xA8], eax
    W8(c.esp + 0x19Cu, uint8_t(0xAu));  // 0044CEEB mov byte ptr [esp+0x19C], 0x0A
    CallAt(c, 0x0011D640, 0x0044CEF8);  // 0044CEF3 call 0x0011D640
    c.ecx = c.esp + 0x30u;  // 0044CEF8 lea ecx, [esp+0x30]
    W8(c.esp + 0x19Cu, uint8_t(0x7u));  // 0044CEFC mov byte ptr [esp+0x19C], 0x07
    CallAt(c, 0x0011D640, 0x0044CF09);  // 0044CF04 call 0x0011D640
    c.edx = c.esp + 0x64u;  // 0044CF09 lea edx, [esp+0x64]
    Push(c, c.edx);  // 0044CF0D push edx
    c.eax = c.esp + 0xACu;  // 0044CF0E lea eax, [esp+0xAC]
    Push(c, c.eax);  // 0044CF15 push eax
    Push(c, c.edi);  // 0044CF16 push edi
    CallAt(c, R32(0x922884u), 0x0044CF1D);  // 0044CF17 call [0x00922884]
    c.esp = c.esp + 0xCu;  // 0044CF1D add esp, 0x0C
    ua = c.esi;
    W8(c.esp + 0x19Cu, uint8_t(0x0u));  // 0044CF22 mov byte ptr [esp+0x19C], 0x00
    if (ua != 0) {  // 0044CF2A jz 0x0044CF35
        Push(c, c.esi);  // 0044CF2C push esi
        CallAt(c, 0x002F5E10, 0x0044CF32);  // 0044CF2D call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0044CF32 add esp, 0x04
    }
    W32(c.esp + 0x19Cu, 0xFFFFFFFFu);  // 0044CF35 mov dword ptr [esp+0x19C], 0xFFFFFFFF
    goto loc_0044CF7B;  // 0044CF40 jmp 0x0044CF7B
loc_0044CF42:
    c.eax = 0u;  // 0044CF42 xor eax, eax
loc_0044CF44:
    Push(c, c.eax);  // 0044CF44 push eax
    Push(c, 0x485DE552u);  // 0044CF45 push 0x485DE552
    Push(c, c.edi);  // 0044CF4A push edi
    Push(c, c.edi);  // 0044CF4B push edi
    Push(c, 0x0u);  // 0044CF4C push 0x00
    Push(c, 0x0u);  // 0044CF4E push 0x00
    Push(c, 0x0u);  // 0044CF50 push 0x00
    CallAt(c, R32(0x922170u), 0x0044CF58);  // 0044CF52 call [0x00922170]
    c.eax = R32(c.esp + 0x40u);  // 0044CF58 mov eax, [esp+0x40]
    c.esp = c.esp + 0x1Cu;  // 0044CF5C add esp, 0x1C
    ua = c.eax;
    W8(c.esp + 0x19Cu, uint8_t(0x0u));  // 0044CF61 mov byte ptr [esp+0x19C], 0x00
    if (ua != 0) {  // 0044CF69 jz 0x0044CF74
        Push(c, c.eax);  // 0044CF6B push eax
        CallAt(c, 0x002F5E10, 0x0044CF71);  // 0044CF6C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0044CF71 add esp, 0x04
    }
    W32(c.esp + 0x19Cu, c.esi);  // 0044CF74 mov [esp+0x19C], esi
loc_0044CF7B:
    c.eax = R32(c.esp + 0x54u);  // 0044CF7B mov eax, [esp+0x54]
    if (c.eax != 0) {  // 0044CF81 jz 0x0044CF8C
        Push(c, c.eax);  // 0044CF83 push eax
        CallAt(c, 0x002F5E10, 0x0044CF89);  // 0044CF84 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0044CF89 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x194u);  // 0044CF8C mov ecx, [esp+0x194]
    c.edi = Pop(c);  // 0044CF93 pop edi
    c.esi = Pop(c);  // 0044CF94 pop esi
    c.ebp = Pop(c);  // 0044CF95 pop ebp
    W32(c.fs_base, c.ecx);  // 0044CF96 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0044CF9D pop ebx
    c.esp = c.esp + 0x190u;  // 0044CF9E add esp, 0x190
    return Ret(c);  // 0044CFA4 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00439E70) { decomp::BroLvl_prologue_RunOn_439E70(ctx); }
DECOMP_FUNC(004492C0) { decomp::BroLvl_prologue_Event3To5Flow_WaitOnObjectLoop_4492C0(ctx); }
DECOMP_FUNC(0044B7C9) { decomp::BroLvl_prologue_Event1Flow_WaitTillLoop_44B7C9(ctx); }
