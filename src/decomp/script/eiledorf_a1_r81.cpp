// script / EILEDORF mission section, agent 1 round 81: eiledorf level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_eiledorf_LastBunkerChain4_WaitOnObject_752A90 (00752A90): the texts targetname, last_bunker_chain4, pgm307, BG_Eilen_int_1, nb_dust10, done; calls Scr_WaitOnObject, ScriptString_FromText, ScriptString_Release, Scr_Wait, BroScr_AmbientPlayOutside, ScriptString_SetText; the script interface's 0x9227F4, 0x9227FC, 0x9226F8, 0x9221CC, 0x922618, 0x9221C4, 0x9221F4, 0x9222B0, 0x92268C, 0x922928, 0x92216C; an SEH frame
void BroLvl_eiledorf_LastBunkerChain4_WaitOnObject_752A90(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00752A90 push 0xFFFFFFFF
    Push(c, 0x366BE2u);  // 00752A92 push 0x366BE2
    c.eax = R32(c.fs_base);  // 00752A97 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00752A9D push eax
    W32(c.fs_base, c.esp);  // 00752A9E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 00752AA5 sub esp, 0x24
    LoadSS(c, 0, R32(0x81F8F8u));  // 00752AA8 movss xmm0, dword ptr [0x0081F8F8]
    c.ecx = R32(0x922044u);  // 00752AB0 mov ecx, [0x00922044]
    Push(c, c.esi);  // 00752AB6 push esi
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00752AB7 movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(0x81F8F4u));  // 00752ABD movss xmm0, dword ptr [0x0081F8F4]
    c.eax = c.esp + 0x10u;  // 00752AC5 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00752AC9 push eax
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00752ACA movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x81F8F0u));  // 00752AD0 movss xmm0, dword ptr [0x0081F8F0]
    Push(c, c.ecx);  // 00752AD8 push ecx
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00752AD9 movss [esp+0x20], xmm0
    CallAt(c, R32(0x9227F4u), 0x00752AE5);  // 00752ADF call [0x009227F4]
    c.xmm[0] = X86Xmm{};  // 00752AE5 xorps xmm0, xmm0
    c.eax = R32(0x922044u);  // 00752AE8 mov eax, [0x00922044]
    c.edx = c.esp + 0x18u;  // 00752AED lea edx, [esp+0x18]
    Push(c, c.edx);  // 00752AF1 push edx
    Push(c, c.eax);  // 00752AF2 push eax
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00752AF3 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00752AF9 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00752AFF movss [esp+0x28], xmm0
    CallAt(c, R32(0x9227FCu), 0x00752B0B);  // 00752B05 call [0x009227FC]
    c.ecx = R32(0x922030u);  // 00752B0B mov ecx, [0x00922030]
    c.edx = R32(c.ecx + 0x890u);  // 00752B11 mov edx, [ecx+0x890]
    Push(c, c.edx);  // 00752B17 push edx
    CallAt(c, 0x0011E780, 0x00752B1D);  // 00752B18 call 0x0011E780
    c.eax = R32(0x922030u);  // 00752B1D mov eax, [0x00922030]
    c.ecx = R32(c.eax + 0x954u);  // 00752B22 mov ecx, [eax+0x954]
    Push(c, c.ecx);  // 00752B28 push ecx
    CallAt(c, 0x0011E780, 0x00752B2E);  // 00752B29 call 0x0011E780
    LoadSS(c, 0, R32(0x81F8F8u));  // 00752B2E movss xmm0, dword ptr [0x0081F8F8]
    c.eax = R32(0x922044u);  // 00752B36 mov eax, [0x00922044]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00752B3B movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x81F8F4u));  // 00752B41 movss xmm0, dword ptr [0x0081F8F4]
    c.edx = c.esp + 0x28u;  // 00752B49 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00752B4D push edx
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00752B4E movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x81F8F0u));  // 00752B54 movss xmm0, dword ptr [0x0081F8F0]
    Push(c, c.eax);  // 00752B5C push eax
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00752B5D movss [esp+0x38], xmm0
    CallAt(c, R32(0x9227F4u), 0x00752B69);  // 00752B63 call [0x009227F4]
    c.xmm[0] = X86Xmm{};  // 00752B69 xorps xmm0, xmm0
    c.edx = R32(0x922044u);  // 00752B6C mov edx, [0x00922044]
    c.ecx = c.esp + 0x30u;  // 00752B72 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00752B76 push ecx
    Push(c, c.edx);  // 00752B77 push edx
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00752B78 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00752B7E movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00752B84 movss [esp+0x40], xmm0
    CallAt(c, R32(0x9227FCu), 0x00752B90);  // 00752B8A call [0x009227FC]
    c.xmm[0] = X86Xmm{};  // 00752B90 xorps xmm0, xmm0
    c.eax = R32(0x922030u);  // 00752B93 mov eax, [0x00922030]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00752B98 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00752B9E movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00752BA4 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x81F8ECu));  // 00752BAA movss xmm0, dword ptr [0x0081F8EC]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00752BB2 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x81F8F4u));  // 00752BB8 movss xmm0, dword ptr [0x0081F8F4]
    Push(c, 0x1u);  // 00752BC0 push 0x01
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00752BC2 movss [esp+0x4C], xmm0
    LoadSS(c, 0, R32(0x81F8F0u));  // 00752BC8 movss xmm0, dword ptr [0x0081F8F0]
    c.ecx = c.esp + 0x3Cu;  // 00752BD0 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 00752BD4 push ecx
    c.edx = c.esp + 0x4Cu;  // 00752BD5 lea edx, [esp+0x4C]
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 00752BD9 movss [esp+0x54], xmm0
    c.eax = R32(c.eax + 0x848u);  // 00752BDF mov eax, [eax+0x848]
    Push(c, c.edx);  // 00752BE5 push edx
    Push(c, c.eax);  // 00752BE6 push eax
    CallAt(c, R32(0x9226F8u), 0x00752BED);  // 00752BE7 call [0x009226F8]
    c.xmm[0] = X86Xmm{};  // 00752BED xorps xmm0, xmm0
    c.eax = R32(0x922030u);  // 00752BF0 mov eax, [0x00922030]
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 00752BF5 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00752BFB movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00752C01 movss [esp+0x5C], xmm0
    LoadSS(c, 0, R32(0x81F8E8u));  // 00752C07 movss xmm0, dword ptr [0x0081F8E8]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00752C0F movss [esp+0x48], xmm0
    LoadSS(c, 0, R32(0x81F8F4u));  // 00752C15 movss xmm0, dword ptr [0x0081F8F4]
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00752C1D movss [esp+0x4C], xmm0
    LoadSS(c, 0, R32(0x81F8F0u));  // 00752C23 movss xmm0, dword ptr [0x0081F8F0]
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00752C2B movss [esp+0x50], xmm0
    c.eax = R32(c.eax + 0x908u);  // 00752C31 mov eax, [eax+0x908]
    Push(c, 0x1u);  // 00752C37 push 0x01
    c.ecx = c.esp + 0x58u;  // 00752C39 lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 00752C3D push ecx
    c.edx = c.esp + 0x50u;  // 00752C3E lea edx, [esp+0x50]
    Push(c, c.edx);  // 00752C42 push edx
    Push(c, c.eax);  // 00752C43 push eax
    CallAt(c, R32(0x9226F8u), 0x00752C4A);  // 00752C44 call [0x009226F8]
    c.esp = c.esp + 0x48u;  // 00752C4A add esp, 0x48
    Push(c, 0x82DDA8u);  // 00752C4D push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 00752C52 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00752C5B);  // 00752C56 call 0x0011EB50
    Push(c, 0x81F8C0u);  // 00752C5B push 0x81F8C0
    c.ecx = c.esp + 0xCu;  // 00752C60 lea ecx, [esp+0x0C]
    W32(c.esp + 0x34u, 0x0u);  // 00752C64 mov dword ptr [esp+0x34], 0x00
    CallAt(c, 0x0011EB50, 0x00752C71);  // 00752C6C call 0x0011EB50
    Push(c, 0x0u);  // 00752C71 push 0x00
    Push(c, 0x0u);  // 00752C73 push 0x00
    c.eax = c.esp + 0x14u;  // 00752C75 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00752C79 push eax
    c.ecx = c.esp + 0x14u;  // 00752C7A lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00752C7E push ecx
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 00752C7F mov byte ptr [esp+0x40], 0x01
    CallAt(c, R32(0x9221CCu), 0x00752C8A);  // 00752C84 call [0x009221CC]
    c.esi = c.esi | 0xFFFFFFFFu;  // 00752C8A or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 00752C8D add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x4u, c.eax);  // 00752C92 mov [esp+0x04], eax
    if (ua == ub) {  // 00752C96 jnz 0x00752CA0
        W32(c.esp + 0x4u, 0x0u);  // 00752C98 mov dword ptr [esp+0x04], 0x00
    }
    c.eax = R32(0x922044u);  // 00752CA0 mov eax, [0x00922044]
    c.edx = c.esp + 0x4u;  // 00752CA5 lea edx, [esp+0x04]
    Push(c, c.edx);  // 00752CA9 push edx
    Push(c, c.eax);  // 00752CAA push eax
    CallAt(c, R32(0x922618u), 0x00752CB1);  // 00752CAB call [0x00922618]
    c.esp = c.esp + 0x8u;  // 00752CB1 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 00752CB4 lea ecx, [esp+0x08]
    W8(c.esp + 0x30u, uint8_t(0x0u));  // 00752CB8 mov byte ptr [esp+0x30], 0x00
    CallAt(c, 0x0011D640, 0x00752CC2);  // 00752CBD call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00752CC2 lea ecx, [esp+0x0C]
    W32(c.esp + 0x30u, c.esi);  // 00752CC6 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x00752CCF);  // 00752CCA call 0x0011D640
    Push(c, 0x81F8E0u);  // 00752CCF push 0x81F8E0
    c.ecx = c.esp + 0x10u;  // 00752CD4 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00752CDD);  // 00752CD8 call 0x0011EB50
    Push(c, 0x0u);  // 00752CDD push 0x00
    Push(c, 0x0u);  // 00752CDF push 0x00
    Push(c, 0x0u);  // 00752CE1 push 0x00
    c.ecx = c.esp + 0x18u;  // 00752CE3 lea ecx, [esp+0x18]
    Push(c, 0xEE2890D4u);  // 00752CE7 push 0xEE2890D4
    Push(c, c.ecx);  // 00752CEC push ecx
    W32(c.esp + 0x44u, 0x2u);  // 00752CED mov dword ptr [esp+0x44], 0x02
    CallAt(c, R32(0x9221C4u), 0x00752CFB);  // 00752CF5 call [0x009221C4]
    c.edx = R32(0x922030u);  // 00752CFB mov edx, [0x00922030]
    c.esp = c.esp + 0x14u;  // 00752D01 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00752D04 lea ecx, [esp+0x0C]
    W32(c.edx + 0x1D0u, c.eax);  // 00752D08 mov [edx+0x1D0], eax
    W32(c.esp + 0x30u, c.esi);  // 00752D0E mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x00752D17);  // 00752D12 call 0x0011D640
    Push(c, 0x3DCCCCCDu);  // 00752D17 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00752D21);  // 00752D1C call 0x0011E4F0
    c.ecx = c.esp;  // 00752D21 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00752D23 mov [esp+0x10], esp
    Push(c, 0x81DEC0u);  // 00752D27 push 0x81DEC0
    CallAt(c, 0x0011EB50, 0x00752D31);  // 00752D2C call 0x0011EB50
    CallAt(c, 0x0018C320, 0x00752D36);  // 00752D31 call 0x0018C320
    c.eax = R32(0x922030u);  // 00752D36 mov eax, [0x00922030]
    W8(c.eax + 0x99Au, uint8_t(0x1u));  // 00752D3B mov byte ptr [eax+0x99A], 0x01
    c.ecx = R32(0x922030u);  // 00752D42 mov ecx, [0x00922030]
    c.esp = c.esp + 0x4u;  // 00752D48 add esp, 0x04
    Push(c, 0x81F8D4u);  // 00752D4B push 0x81F8D4
    c.ecx = c.ecx + 0x95Cu;  // 00752D50 add ecx, 0x95C
    CallAt(c, 0x0011DD20, 0x00752D5B);  // 00752D56 call 0x0011DD20
    c.ecx = R32(0x922030u);  // 00752D5B mov ecx, [0x00922030]
    c.eax = R32(c.ecx + 0x850u);  // 00752D61 mov eax, [ecx+0x850]
    if (c.eax != 0) {  // 00752D69 jz 0x00752D85
        Push(c, c.eax);  // 00752D6B push eax
        CallAt(c, R32(0x9221F4u), 0x00752D72);  // 00752D6C call [0x009221F4]
        c.edx = R32(0x922030u);  // 00752D72 mov edx, [0x00922030]
        c.esp = c.esp + 0x4u;  // 00752D78 add esp, 0x04
        W32(c.edx + 0x850u, 0x0u);  // 00752D7B mov dword ptr [edx+0x850], 0x00
    }
    Push(c, 0x83AE34u);  // 00752D85 push 0x83AE34
    c.ecx = c.esp + 0x10u;  // 00752D8A lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00752D93);  // 00752D8E call 0x0011EB50
    Push(c, 0x5C578BA7u);  // 00752D93 push 0x5C578BA7
    c.eax = c.esp + 0x10u;  // 00752D98 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00752D9C push eax
    Push(c, 0x1u);  // 00752D9D push 0x01
    W32(c.esp + 0x3Cu, 0x3u);  // 00752D9F mov dword ptr [esp+0x3C], 0x03
    CallAt(c, R32(0x9222B0u), 0x00752DAD);  // 00752DA7 call [0x009222B0]
    c.esp = c.esp + 0xCu;  // 00752DAD add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 00752DB0 lea ecx, [esp+0x0C]
    W32(c.esp + 0x30u, c.esi);  // 00752DB4 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x00752DBD);  // 00752DB8 call 0x0011D640
    Push(c, 0x83AE34u);  // 00752DBD push 0x83AE34
    c.ecx = c.esp + 0x10u;  // 00752DC2 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00752DCB);  // 00752DC6 call 0x0011EB50
    Push(c, 0x5C578BA5u);  // 00752DCB push 0x5C578BA5
    c.ecx = c.esp + 0x10u;  // 00752DD0 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00752DD4 push ecx
    Push(c, 0x2u);  // 00752DD5 push 0x02
    W32(c.esp + 0x3Cu, 0x4u);  // 00752DD7 mov dword ptr [esp+0x3C], 0x04
    CallAt(c, R32(0x9222B0u), 0x00752DE5);  // 00752DDF call [0x009222B0]
    c.esp = c.esp + 0xCu;  // 00752DE5 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 00752DE8 lea ecx, [esp+0x0C]
    W32(c.esp + 0x30u, c.esi);  // 00752DEC mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x00752DF5);  // 00752DF0 call 0x0011D640
    Push(c, 0x83AE34u);  // 00752DF5 push 0x83AE34
    c.ecx = c.esp + 0x10u;  // 00752DFA lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00752E03);  // 00752DFE call 0x0011EB50
    Push(c, 0x8AF174EAu);  // 00752E03 push 0x8AF174EA
    c.edx = c.esp + 0x10u;  // 00752E08 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00752E0C push edx
    Push(c, 0x3u);  // 00752E0D push 0x03
    W32(c.esp + 0x3Cu, 0x5u);  // 00752E0F mov dword ptr [esp+0x3C], 0x05
    CallAt(c, R32(0x9222B0u), 0x00752E1D);  // 00752E17 call [0x009222B0]
    c.esp = c.esp + 0xCu;  // 00752E1D add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 00752E20 lea ecx, [esp+0x0C]
    W32(c.esp + 0x30u, c.esi);  // 00752E24 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x00752E2D);  // 00752E28 call 0x0011D640
    Push(c, 0x83AE34u);  // 00752E2D push 0x83AE34
    c.ecx = c.esp + 0x10u;  // 00752E32 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00752E3B);  // 00752E36 call 0x0011EB50
    Push(c, 0x5C578BA3u);  // 00752E3B push 0x5C578BA3
    c.eax = c.esp + 0x10u;  // 00752E40 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00752E44 push eax
    Push(c, 0x4u);  // 00752E45 push 0x04
    W32(c.esp + 0x3Cu, 0x6u);  // 00752E47 mov dword ptr [esp+0x3C], 0x06
    CallAt(c, R32(0x9222B0u), 0x00752E55);  // 00752E4F call [0x009222B0]
    c.esp = c.esp + 0xCu;  // 00752E55 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 00752E58 lea ecx, [esp+0x0C]
    W32(c.esp + 0x30u, c.esi);  // 00752E5C mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x00752E65);  // 00752E60 call 0x0011D640
    c.ecx = R32(0x922044u);  // 00752E65 mov ecx, [0x00922044]
    c.edx = R32(0x922030u);  // 00752E6B mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x848u);  // 00752E71 mov eax, [edx+0x848]
    Push(c, c.ecx);  // 00752E77 push ecx
    Push(c, c.eax);  // 00752E78 push eax
    CallAt(c, R32(0x92268Cu), 0x00752E7F);  // 00752E79 call [0x0092268C]
    c.ecx = R32(0x922044u);  // 00752E7F mov ecx, [0x00922044]
    c.edx = R32(0x922030u);  // 00752E85 mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x908u);  // 00752E8B mov eax, [edx+0x908]
    Push(c, c.ecx);  // 00752E91 push ecx
    Push(c, c.eax);  // 00752E92 push eax
    CallAt(c, R32(0x92268Cu), 0x00752E99);  // 00752E93 call [0x0092268C]
    c.eax = R32(0x922030u);  // 00752E99 mov eax, [0x00922030]
    c.esp = c.esp + 0x10u;  // 00752E9E add esp, 0x10
    if (c.eax != 0) {  // 00752EA3 jz 0x00752EAA
        c.eax = c.eax + 0x4u;  // 00752EA5 add eax, 0x04
        goto loc_00752EAC;  // 00752EA8 jmp 0x00752EAC
    }
    c.eax = 0u;  // 00752EAA xor eax, eax
loc_00752EAC:
    c.esi = R32(c.eax);  // 00752EAC mov esi, [eax]
    Push(c, 0xCu);  // 00752EAE push 0x0C
    CallAt(c, R32(0x922928u), 0x00752EB6);  // 00752EB0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00752EB6 add esp, 0x04
    if (c.eax != 0) {  // 00752EBB jz 0x00752ECF
        W32(c.eax, 0x7F5BA0u);  // 00752EBD mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x74EDF0u);  // 00752EC3 mov dword ptr [eax+0x04], 0x74EDF0
        W32(c.eax + 0x8u, c.esi);  // 00752ECA mov [eax+0x08], esi
        goto loc_00752ED1;  // 00752ECD jmp 0x00752ED1
    }
    c.eax = 0u;  // 00752ECF xor eax, eax
loc_00752ED1:
    Push(c, 0x0u);  // 00752ED1 push 0x00
    Push(c, c.eax);  // 00752ED3 push eax
    Push(c, c.esi);  // 00752ED4 push esi
    Push(c, 0x0u);  // 00752ED5 push 0x00
    Push(c, 0x0u);  // 00752ED7 push 0x00
    Push(c, 0x0u);  // 00752ED9 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00752EE1);  // 00752EDB call [0x0092216C]
    c.eax = R32(0x922030u);  // 00752EE1 mov eax, [0x00922030]
    c.esp = c.esp + 0x18u;  // 00752EE6 add esp, 0x18
    if (c.eax != 0) {  // 00752EEB jz 0x00752EF2
        c.eax = c.eax + 0x4u;  // 00752EED add eax, 0x04
        goto loc_00752EF4;  // 00752EF0 jmp 0x00752EF4
    }
    c.eax = 0u;  // 00752EF2 xor eax, eax
loc_00752EF4:
    c.esi = R32(c.eax);  // 00752EF4 mov esi, [eax]
    Push(c, 0xCu);  // 00752EF6 push 0x0C
    CallAt(c, R32(0x922928u), 0x00752EFE);  // 00752EF8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00752EFE add esp, 0x04
    if (c.eax != 0) {  // 00752F03 jz 0x00752F17
        W32(c.eax, 0x7F5BA0u);  // 00752F05 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x752130u);  // 00752F0B mov dword ptr [eax+0x04], 0x752130
        W32(c.eax + 0x8u, c.esi);  // 00752F12 mov [eax+0x08], esi
        goto loc_00752F19;  // 00752F15 jmp 0x00752F19
    }
    c.eax = 0u;  // 00752F17 xor eax, eax
loc_00752F19:
    Push(c, 0x0u);  // 00752F19 push 0x00
    Push(c, c.eax);  // 00752F1B push eax
    Push(c, c.esi);  // 00752F1C push esi
    Push(c, 0x0u);  // 00752F1D push 0x00
    Push(c, 0x0u);  // 00752F1F push 0x00
    Push(c, 0x0u);  // 00752F21 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00752F29);  // 00752F23 call [0x0092216C]
    c.ecx = R32(c.esp + 0x40u);  // 00752F29 mov ecx, [esp+0x40]
    c.esp = c.esp + 0x18u;  // 00752F2D add esp, 0x18
    W32(c.fs_base, c.ecx);  // 00752F30 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00752F37 pop esi
    c.esp = c.esp + 0x30u;  // 00752F38 add esp, 0x30
    return Ret(c);  // 00752F3B ret
}

// BroLvl_eiledorf_NorthTrenchChain8_WaitOnObject_753A50 (00753A50): the texts targetname, north_trench_chain8, pgm302, BG_Eilen_int_1, nb_dust9, done, last_trench_germans; calls Scr_WaitOnObject, ScriptString_FromText, ScriptString_Release, Scr_Wait, BroScr_AmbientPlayOutside, ScriptString_SetText, BroLvl_eilendorf_SpawnGroupByTargetname; the script interface's 0x9227F4, 0x9227FC, 0x9226F8, 0x9221CC, 0x922618, 0x9221C4, 0x9221F4, 0x9222B0, 0x92268C, 0x922928, 0x92216C; an SEH frame
void BroLvl_eiledorf_NorthTrenchChain8_WaitOnObject_753A50(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00753A50 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00753A56 push 0xFFFFFFFF
    Push(c, 0x366CE8u);  // 00753A58 push 0x366CE8
    Push(c, c.eax);  // 00753A5D push eax
    c.eax = R32(0x922030u);  // 00753A5E mov eax, [0x00922030]
    W32(c.fs_base, c.esp);  // 00753A63 mov fs:[0x00000000], esp
    SetLow8(c.eax, uint32_t(R8(c.eax + 0x84Cu)));  // 00753A6A mov al, byte ptr [eax+0x84C]
    c.esp = c.esp - 0x24u;  // 00753A70 sub esp, 0x24
    ua = (c.eax & 0xFF);
    Push(c, c.esi);  // 00753A75 push esi
    if (ua == 0) {  // 00753A76 jnz 0x00753AE6
        LoadSS(c, 0, R32(0x81FA88u));  // 00753A78 movss xmm0, dword ptr [0x0081FA88]
        c.edx = R32(0x922044u);  // 00753A80 mov edx, [0x00922044]
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00753A86 movss [esp+0x10], xmm0
        LoadSS(c, 0, R32(0x81FA84u));  // 00753A8C movss xmm0, dword ptr [0x0081FA84]
        c.ecx = c.esp + 0x10u;  // 00753A94 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 00753A98 push ecx
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00753A99 movss [esp+0x18], xmm0
        LoadSS(c, 0, R32(0x81FA80u));  // 00753A9F movss xmm0, dword ptr [0x0081FA80]
        Push(c, c.edx);  // 00753AA7 push edx
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00753AA8 movss [esp+0x20], xmm0
        CallAt(c, R32(0x9227F4u), 0x00753AB4);  // 00753AAE call [0x009227F4]
        c.ecx = R32(0x922044u);  // 00753AB4 mov ecx, [0x00922044]
        c.xmm[0] = X86Xmm{};  // 00753ABA xorps xmm0, xmm0
        LoadSS(c, 1, R32(0x83EB60u));  // 00753ABD movss xmm1, dword ptr [0x0083EB60]
        c.eax = c.esp + 0x18u;  // 00753AC5 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00753AC9 push eax
        Push(c, c.ecx);  // 00753ACA push ecx
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00753ACB movss [esp+0x20], xmm0
        W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 00753AD1 movss [esp+0x24], xmm1
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00753AD7 movss [esp+0x28], xmm0
        CallAt(c, R32(0x9227FCu), 0x00753AE3);  // 00753ADD call [0x009227FC]
        c.esp = c.esp + 0x10u;  // 00753AE3 add esp, 0x10
    }
    c.edx = R32(0x922030u);  // 00753AE6 mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x8C8u);  // 00753AEC mov eax, [edx+0x8C8]
    Push(c, c.eax);  // 00753AF2 push eax
    CallAt(c, 0x0011E780, 0x00753AF8);  // 00753AF3 call 0x0011E780
    c.eax = R32(0x922030u);  // 00753AF8 mov eax, [0x00922030]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x84Cu)));  // 00753AFD mov cl, byte ptr [eax+0x84C]
    c.esp = c.esp + 0x4u;  // 00753B03 add esp, 0x04
    if ((c.ecx & 0xFF) == 0) {  // 00753B08 jnz 0x00753BD6
        c.xmm[0] = X86Xmm{};  // 00753B0E xorps xmm0, xmm0
        LoadSS(c, 1, R32(0x83EB60u));  // 00753B11 movss xmm1, dword ptr [0x0083EB60]
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00753B19 movss [esp+0x10], xmm0
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00753B1F movss [esp+0x18], xmm0
        LoadSS(c, 0, R32(0x81FA7Cu));  // 00753B25 movss xmm0, dword ptr [0x0081FA7C]
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00753B2D movss [esp+0x1C], xmm0
        LoadSS(c, 0, R32(0x81FA78u));  // 00753B33 movss xmm0, dword ptr [0x0081FA78]
        Push(c, 0x1u);  // 00753B3B push 0x01
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00753B3D movss [esp+0x24], xmm0
        LoadSS(c, 0, R32(0x818684u));  // 00753B43 movss xmm0, dword ptr [0x00818684]
        c.ecx = c.esp + 0x14u;  // 00753B4B lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00753B4F push ecx
        c.edx = c.esp + 0x24u;  // 00753B50 lea edx, [esp+0x24]
        W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 00753B54 movss [esp+0x1C], xmm1
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00753B5A movss [esp+0x2C], xmm0
        c.eax = R32(c.eax + 0x848u);  // 00753B60 mov eax, [eax+0x848]
        Push(c, c.edx);  // 00753B66 push edx
        Push(c, c.eax);  // 00753B67 push eax
        CallAt(c, R32(0x9226F8u), 0x00753B6E);  // 00753B68 call [0x009226F8]
        c.xmm[0] = X86Xmm{};  // 00753B6E xorps xmm0, xmm0
        LoadSS(c, 1, R32(0x83EB60u));  // 00753B71 movss xmm1, dword ptr [0x0083EB60]
        c.eax = R32(0x922030u);  // 00753B79 mov eax, [0x00922030]
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00753B7E movss [esp+0x2C], xmm0
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00753B84 movss [esp+0x34], xmm0
        LoadSS(c, 0, R32(0x81FA7Cu));  // 00753B8A movss xmm0, dword ptr [0x0081FA7C]
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00753B92 movss [esp+0x20], xmm0
        LoadSS(c, 0, R32(0x81FA74u));  // 00753B98 movss xmm0, dword ptr [0x0081FA74]
        Push(c, 0x1u);  // 00753BA0 push 0x01
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00753BA2 movss [esp+0x28], xmm0
        LoadSS(c, 0, R32(0x818684u));  // 00753BA8 movss xmm0, dword ptr [0x00818684]
        c.ecx = c.esp + 0x30u;  // 00753BB0 lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 00753BB4 push ecx
        c.edx = c.esp + 0x28u;  // 00753BB5 lea edx, [esp+0x28]
        W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 00753BB9 movss [esp+0x38], xmm1
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00753BBF movss [esp+0x30], xmm0
        c.eax = R32(c.eax + 0x908u);  // 00753BC5 mov eax, [eax+0x908]
        Push(c, c.edx);  // 00753BCB push edx
        Push(c, c.eax);  // 00753BCC push eax
        CallAt(c, R32(0x9226F8u), 0x00753BD3);  // 00753BCD call [0x009226F8]
        c.esp = c.esp + 0x20u;  // 00753BD3 add esp, 0x20
    }
    Push(c, 0x82DDA8u);  // 00753BD6 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 00753BDB lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00753BE4);  // 00753BDF call 0x0011EB50
    Push(c, 0x81FA60u);  // 00753BE4 push 0x81FA60
    c.ecx = c.esp + 0xCu;  // 00753BE9 lea ecx, [esp+0x0C]
    W32(c.esp + 0x34u, 0x0u);  // 00753BED mov dword ptr [esp+0x34], 0x00
    CallAt(c, 0x0011EB50, 0x00753BFA);  // 00753BF5 call 0x0011EB50
    Push(c, 0x0u);  // 00753BFA push 0x00
    Push(c, 0x0u);  // 00753BFC push 0x00
    c.eax = c.esp + 0x14u;  // 00753BFE lea eax, [esp+0x14]
    Push(c, c.eax);  // 00753C02 push eax
    c.ecx = c.esp + 0x14u;  // 00753C03 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00753C07 push ecx
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 00753C08 mov byte ptr [esp+0x40], 0x01
    CallAt(c, R32(0x9221CCu), 0x00753C13);  // 00753C0D call [0x009221CC]
    c.esi = c.esi | 0xFFFFFFFFu;  // 00753C13 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 00753C16 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x4u, c.eax);  // 00753C1B mov [esp+0x04], eax
    if (ua == ub) {  // 00753C1F jnz 0x00753C29
        W32(c.esp + 0x4u, 0x0u);  // 00753C21 mov dword ptr [esp+0x04], 0x00
    }
    c.eax = R32(0x922044u);  // 00753C29 mov eax, [0x00922044]
    c.edx = c.esp + 0x4u;  // 00753C2E lea edx, [esp+0x04]
    Push(c, c.edx);  // 00753C32 push edx
    Push(c, c.eax);  // 00753C33 push eax
    CallAt(c, R32(0x922618u), 0x00753C3A);  // 00753C34 call [0x00922618]
    c.esp = c.esp + 0x8u;  // 00753C3A add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 00753C3D lea ecx, [esp+0x08]
    W8(c.esp + 0x30u, uint8_t(0x0u));  // 00753C41 mov byte ptr [esp+0x30], 0x00
    CallAt(c, 0x0011D640, 0x00753C4B);  // 00753C46 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00753C4B lea ecx, [esp+0x0C]
    W32(c.esp + 0x30u, c.esi);  // 00753C4F mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x00753C58);  // 00753C53 call 0x0011D640
    Push(c, 0x81FA58u);  // 00753C58 push 0x81FA58
    c.ecx = c.esp + 0x10u;  // 00753C5D lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00753C66);  // 00753C61 call 0x0011EB50
    Push(c, 0x0u);  // 00753C66 push 0x00
    Push(c, 0x0u);  // 00753C68 push 0x00
    Push(c, 0x0u);  // 00753C6A push 0x00
    c.ecx = c.esp + 0x18u;  // 00753C6C lea ecx, [esp+0x18]
    Push(c, 0xEE2890D4u);  // 00753C70 push 0xEE2890D4
    Push(c, c.ecx);  // 00753C75 push ecx
    W32(c.esp + 0x44u, 0x2u);  // 00753C76 mov dword ptr [esp+0x44], 0x02
    CallAt(c, R32(0x9221C4u), 0x00753C84);  // 00753C7E call [0x009221C4]
    c.edx = R32(0x922030u);  // 00753C84 mov edx, [0x00922030]
    c.esp = c.esp + 0x14u;  // 00753C8A add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00753C8D lea ecx, [esp+0x0C]
    W32(c.edx + 0x1D0u, c.eax);  // 00753C91 mov [edx+0x1D0], eax
    W32(c.esp + 0x30u, c.esi);  // 00753C97 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x00753CA0);  // 00753C9B call 0x0011D640
    Push(c, 0x3DCCCCCDu);  // 00753CA0 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00753CAA);  // 00753CA5 call 0x0011E4F0
    c.ecx = c.esp;  // 00753CAA mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00753CAC mov [esp+0x10], esp
    Push(c, 0x81DEC0u);  // 00753CB0 push 0x81DEC0
    CallAt(c, 0x0011EB50, 0x00753CBA);  // 00753CB5 call 0x0011EB50
    CallAt(c, 0x0018C320, 0x00753CBF);  // 00753CBA call 0x0018C320
    c.eax = R32(0x922030u);  // 00753CBF mov eax, [0x00922030]
    W8(c.eax + 0x99Au, uint8_t(0x1u));  // 00753CC4 mov byte ptr [eax+0x99A], 0x01
    c.ecx = R32(0x922030u);  // 00753CCB mov ecx, [0x00922030]
    c.esp = c.esp + 0x4u;  // 00753CD1 add esp, 0x04
    Push(c, 0x81FA4Cu);  // 00753CD4 push 0x81FA4C
    c.ecx = c.ecx + 0x95Cu;  // 00753CD9 add ecx, 0x95C
    CallAt(c, 0x0011DD20, 0x00753CE4);  // 00753CDF call 0x0011DD20
    c.ecx = R32(0x922030u);  // 00753CE4 mov ecx, [0x00922030]
    c.eax = R32(c.ecx + 0x850u);  // 00753CEA mov eax, [ecx+0x850]
    if (c.eax != 0) {  // 00753CF2 jz 0x00753D0E
        Push(c, c.eax);  // 00753CF4 push eax
        CallAt(c, R32(0x9221F4u), 0x00753CFB);  // 00753CF5 call [0x009221F4]
        c.edx = R32(0x922030u);  // 00753CFB mov edx, [0x00922030]
        c.esp = c.esp + 0x4u;  // 00753D01 add esp, 0x04
        W32(c.edx + 0x850u, 0x0u);  // 00753D04 mov dword ptr [edx+0x850], 0x00
    }
    Push(c, 0x83AE34u);  // 00753D0E push 0x83AE34
    c.ecx = c.esp + 0x10u;  // 00753D13 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00753D1C);  // 00753D17 call 0x0011EB50
    Push(c, 0x5C578BA7u);  // 00753D1C push 0x5C578BA7
    c.eax = c.esp + 0x10u;  // 00753D21 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00753D25 push eax
    Push(c, 0x1u);  // 00753D26 push 0x01
    W32(c.esp + 0x3Cu, 0x3u);  // 00753D28 mov dword ptr [esp+0x3C], 0x03
    CallAt(c, R32(0x9222B0u), 0x00753D36);  // 00753D30 call [0x009222B0]
    c.esp = c.esp + 0xCu;  // 00753D36 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 00753D39 lea ecx, [esp+0x0C]
    W32(c.esp + 0x30u, c.esi);  // 00753D3D mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x00753D46);  // 00753D41 call 0x0011D640
    Push(c, 0x83AE34u);  // 00753D46 push 0x83AE34
    c.ecx = c.esp + 0x10u;  // 00753D4B lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00753D54);  // 00753D4F call 0x0011EB50
    Push(c, 0x5C578BA5u);  // 00753D54 push 0x5C578BA5
    c.ecx = c.esp + 0x10u;  // 00753D59 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00753D5D push ecx
    Push(c, 0x2u);  // 00753D5E push 0x02
    W32(c.esp + 0x3Cu, 0x4u);  // 00753D60 mov dword ptr [esp+0x3C], 0x04
    CallAt(c, R32(0x9222B0u), 0x00753D6E);  // 00753D68 call [0x009222B0]
    c.esp = c.esp + 0xCu;  // 00753D6E add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 00753D71 lea ecx, [esp+0x0C]
    W32(c.esp + 0x30u, c.esi);  // 00753D75 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x00753D7E);  // 00753D79 call 0x0011D640
    Push(c, 0x83AE34u);  // 00753D7E push 0x83AE34
    c.ecx = c.esp + 0x10u;  // 00753D83 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00753D8C);  // 00753D87 call 0x0011EB50
    Push(c, 0x8AF174EAu);  // 00753D8C push 0x8AF174EA
    c.edx = c.esp + 0x10u;  // 00753D91 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00753D95 push edx
    Push(c, 0x3u);  // 00753D96 push 0x03
    W32(c.esp + 0x3Cu, 0x5u);  // 00753D98 mov dword ptr [esp+0x3C], 0x05
    CallAt(c, R32(0x9222B0u), 0x00753DA6);  // 00753DA0 call [0x009222B0]
    c.esp = c.esp + 0xCu;  // 00753DA6 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 00753DA9 lea ecx, [esp+0x0C]
    W32(c.esp + 0x30u, c.esi);  // 00753DAD mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x00753DB6);  // 00753DB1 call 0x0011D640
    Push(c, 0x83AE34u);  // 00753DB6 push 0x83AE34
    c.ecx = c.esp + 0x10u;  // 00753DBB lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00753DC4);  // 00753DBF call 0x0011EB50
    Push(c, 0x5C578BA3u);  // 00753DC4 push 0x5C578BA3
    c.eax = c.esp + 0x10u;  // 00753DC9 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00753DCD push eax
    Push(c, 0x4u);  // 00753DCE push 0x04
    W32(c.esp + 0x3Cu, 0x6u);  // 00753DD0 mov dword ptr [esp+0x3C], 0x06
    CallAt(c, R32(0x9222B0u), 0x00753DDE);  // 00753DD8 call [0x009222B0]
    c.esp = c.esp + 0xCu;  // 00753DDE add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 00753DE1 lea ecx, [esp+0x0C]
    W32(c.esp + 0x30u, c.esi);  // 00753DE5 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x00753DEE);  // 00753DE9 call 0x0011D640
    c.ecx = R32(0x922030u);  // 00753DEE mov ecx, [0x00922030]
    c.edx = R32(0x922044u);  // 00753DF4 mov edx, [0x00922044]
    c.eax = R32(c.ecx + 0x848u);  // 00753DFA mov eax, [ecx+0x848]
    Push(c, c.edx);  // 00753E00 push edx
    Push(c, c.eax);  // 00753E01 push eax
    CallAt(c, R32(0x92268Cu), 0x00753E08);  // 00753E02 call [0x0092268C]
    c.eax = R32(0x922030u);  // 00753E08 mov eax, [0x00922030]
    c.ecx = R32(0x922044u);  // 00753E0D mov ecx, [0x00922044]
    c.eax = R32(c.eax + 0x908u);  // 00753E13 mov eax, [eax+0x908]
    Push(c, c.ecx);  // 00753E19 push ecx
    Push(c, c.eax);  // 00753E1A push eax
    CallAt(c, R32(0x92268Cu), 0x00753E21);  // 00753E1B call [0x0092268C]
    c.eax = R32(0x922030u);  // 00753E21 mov eax, [0x00922030]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x84Cu)));  // 00753E26 mov cl, byte ptr [eax+0x84C]
    c.esp = c.esp + 0x10u;  // 00753E2C add esp, 0x10
    if ((c.ecx & 0xFF) != 0) {  // 00753E31 jz 0x00753E5B
        Push(c, c.ecx);  // 00753E33 push ecx
        W32(c.esp + 0x10u, c.esp);  // 00753E34 mov [esp+0x10], esp
        c.eax = c.esp;  // 00753E38 mov eax, esp
        Push(c, c.ecx);  // 00753E3A push ecx
        c.ecx = c.esp;  // 00753E3B mov ecx, esp
        W32(c.esp + 0x14u, c.esp);  // 00753E3D mov [esp+0x14], esp
        Push(c, 0x81F348u);  // 00753E41 push 0x81F348
        W8(c.eax, uint8_t(0x1u));  // 00753E46 mov byte ptr [eax], 0x01
        CallAt(c, 0x0011EB50, 0x00753E4E);  // 00753E49 call 0x0011EB50
        CallAt(c, 0x0074A5D0, 0x00753E53);  // 00753E4E call 0x0074A5D0
        c.eax = R32(0x922030u);  // 00753E53 mov eax, [0x00922030]
        c.esp = c.esp + 0x8u;  // 00753E58 add esp, 0x08
    }
    if (c.eax != 0) {  // 00753E5D jz 0x00753E64
        c.eax = c.eax + 0x4u;  // 00753E5F add eax, 0x04
        goto loc_00753E66;  // 00753E62 jmp 0x00753E66
    }
    c.eax = 0u;  // 00753E64 xor eax, eax
loc_00753E66:
    c.esi = R32(c.eax);  // 00753E66 mov esi, [eax]
    Push(c, 0xCu);  // 00753E68 push 0x0C
    CallAt(c, R32(0x922928u), 0x00753E70);  // 00753E6A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00753E70 add esp, 0x04
    if (c.eax != 0) {  // 00753E75 jz 0x00753E89
        W32(c.eax, 0x7F5BA0u);  // 00753E77 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x74EDF0u);  // 00753E7D mov dword ptr [eax+0x04], 0x74EDF0
        W32(c.eax + 0x8u, c.esi);  // 00753E84 mov [eax+0x08], esi
        goto loc_00753E8B;  // 00753E87 jmp 0x00753E8B
    }
    c.eax = 0u;  // 00753E89 xor eax, eax
loc_00753E8B:
    Push(c, 0x0u);  // 00753E8B push 0x00
    Push(c, c.eax);  // 00753E8D push eax
    Push(c, c.esi);  // 00753E8E push esi
    Push(c, 0x0u);  // 00753E8F push 0x00
    Push(c, 0x0u);  // 00753E91 push 0x00
    Push(c, 0x0u);  // 00753E93 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00753E9B);  // 00753E95 call [0x0092216C]
    c.eax = R32(0x922030u);  // 00753E9B mov eax, [0x00922030]
    c.esp = c.esp + 0x18u;  // 00753EA0 add esp, 0x18
    if (c.eax != 0) {  // 00753EA5 jz 0x00753EAC
        c.eax = c.eax + 0x4u;  // 00753EA7 add eax, 0x04
        goto loc_00753EAE;  // 00753EAA jmp 0x00753EAE
    }
    c.eax = 0u;  // 00753EAC xor eax, eax
loc_00753EAE:
    c.esi = R32(c.eax);  // 00753EAE mov esi, [eax]
    Push(c, 0xCu);  // 00753EB0 push 0x0C
    CallAt(c, R32(0x922928u), 0x00753EB8);  // 00753EB2 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00753EB8 add esp, 0x04
    if (c.eax != 0) {  // 00753EBD jz 0x00753ED1
        W32(c.eax, 0x7F5BA0u);  // 00753EBF mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x7531D0u);  // 00753EC5 mov dword ptr [eax+0x04], 0x7531D0
        W32(c.eax + 0x8u, c.esi);  // 00753ECC mov [eax+0x08], esi
        goto loc_00753ED3;  // 00753ECF jmp 0x00753ED3
    }
    c.eax = 0u;  // 00753ED1 xor eax, eax
loc_00753ED3:
    Push(c, 0x0u);  // 00753ED3 push 0x00
    Push(c, c.eax);  // 00753ED5 push eax
    Push(c, c.esi);  // 00753ED6 push esi
    Push(c, 0x0u);  // 00753ED7 push 0x00
    Push(c, 0x0u);  // 00753ED9 push 0x00
    Push(c, 0x0u);  // 00753EDB push 0x00
    CallAt(c, R32(0x92216Cu), 0x00753EE3);  // 00753EDD call [0x0092216C]
    c.ecx = R32(c.esp + 0x40u);  // 00753EE3 mov ecx, [esp+0x40]
    c.esp = c.esp + 0x18u;  // 00753EE7 add esp, 0x18
    W32(c.fs_base, c.ecx);  // 00753EEA mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00753EF1 pop esi
    c.esp = c.esp + 0x30u;  // 00753EF2 add esp, 0x30
    return Ret(c);  // 00753EF5 ret
}

// BroLvl_eiledorf_PreCommChain_2_WaitOnObject_756030 (00756030): the texts targetname, pgm292, comm_door_node, done, nb_walk3, pre_comm_chain, pgm475; calls Scr_WaitOnObject, ScriptString_FromText, ScriptString_Release, BroLvl_eilendorf_CemeteryGates, Scr_StartThread_ent_str_PROLOGUE, Scr_Wait; the script interface's 0x9227F4, 0x9227FC, 0x9221CC, 0x922AB8, 0x9226F8, 0x9222B0, 0x922618, 0x9221C4, 0x922928, 0x92216C; an SEH frame
void BroLvl_eiledorf_PreCommChain_2_WaitOnObject_756030(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00756030 push 0xFFFFFFFF
    Push(c, 0x366FFAu);  // 00756032 push 0x366FFA
    c.eax = R32(c.fs_base);  // 00756037 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0075603D push eax
    W32(c.fs_base, c.esp);  // 0075603E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 00756045 sub esp, 0x30
    LoadSS(c, 0, R32(0x81FD38u));  // 00756048 movss xmm0, dword ptr [0x0081FD38]
    c.ecx = R32(0x922044u);  // 00756050 mov ecx, [0x00922044]
    Push(c, c.esi);  // 00756056 push esi
    Push(c, c.edi);  // 00756057 push edi
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00756058 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x81FD34u));  // 0075605E movss xmm0, dword ptr [0x0081FD34]
    c.eax = c.esp + 0x14u;  // 00756066 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0075606A push eax
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0075606B movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x81FD30u));  // 00756071 movss xmm0, dword ptr [0x0081FD30]
    Push(c, c.ecx);  // 00756079 push ecx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0075607A movss [esp+0x24], xmm0
    CallAt(c, R32(0x9227F4u), 0x00756086);  // 00756080 call [0x009227F4]
    c.eax = R32(0x922044u);  // 00756086 mov eax, [0x00922044]
    c.xmm[0] = X86Xmm{};  // 0075608B xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB60u));  // 0075608E movss xmm1, dword ptr [0x0083EB60]
    c.edx = c.esp + 0x1Cu;  // 00756096 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0075609A push edx
    Push(c, c.eax);  // 0075609B push eax
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0075609C movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 007560A2 movss [esp+0x28], xmm1
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 007560A8 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x9227FCu), 0x007560B4);  // 007560AE call [0x009227FC]
    c.ecx = R32(0x922030u);  // 007560B4 mov ecx, [0x00922030]
    W8(c.ecx + 0x88Cu, uint8_t(0x1u));  // 007560BA mov byte ptr [ecx+0x88C], 0x01
    c.edx = R32(0x922030u);  // 007560C1 mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x990u);  // 007560C7 mov eax, [edx+0x990]
    Push(c, c.eax);  // 007560CD push eax
    CallAt(c, 0x0011E780, 0x007560D3);  // 007560CE call 0x0011E780
    c.esp = c.esp + 0x14u;  // 007560D3 add esp, 0x14
    Push(c, 0x82DDA8u);  // 007560D6 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 007560DB lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x007560E4);  // 007560DF call 0x0011EB50
    Push(c, 0x81FD28u);  // 007560E4 push 0x81FD28
    c.ecx = c.esp + 0xCu;  // 007560E9 lea ecx, [esp+0x0C]
    W32(c.esp + 0x44u, 0x0u);  // 007560ED mov dword ptr [esp+0x44], 0x00
    CallAt(c, 0x0011EB50, 0x007560FA);  // 007560F5 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 007560FA xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB64u));  // 007560FD movss xmm1, dword ptr [0x0083EB64]
    Push(c, 0x0u);  // 00756105 push 0x00
    Push(c, 0x0u);  // 00756107 push 0x00
    c.ecx = c.esp + 0x14u;  // 00756109 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0075610D push ecx
    c.edx = c.esp + 0x14u;  // 0075610E lea edx, [esp+0x14]
    Push(c, c.edx);  // 00756112 push edx
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 00756113 mov byte ptr [esp+0x50], 0x01
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00756118 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 0075611E movss [esp+0x28], xmm1
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00756124 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x9221CCu), 0x00756130);  // 0075612A call [0x009221CC]
    c.esi = c.esi | 0xFFFFFFFFu;  // 00756130 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 00756133 add esp, 0x10
    if (c.eax == c.esi) {  // 00756138 jnz 0x0075613C
        c.eax = 0u;  // 0075613A xor eax, eax
    }
    Push(c, c.eax);  // 0075613C push eax
    c.eax = c.esp + 0x30u;  // 0075613D lea eax, [esp+0x30]
    Push(c, c.eax);  // 00756141 push eax
    CallAt(c, R32(0x922AB8u), 0x00756148);  // 00756142 call [0x00922AB8]
    c.ecx = R32(c.eax);  // 00756148 mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 0075614A mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 0075614E mov edx, [eax+0x04]
    c.ecx = R32(0x922030u);  // 00756151 mov ecx, [0x00922030]
    W32(c.esp + 0x2Cu, c.edx);  // 00756157 mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 0075615B mov eax, [eax+0x08]
    Push(c, 0x1u);  // 0075615E push 0x01
    W32(c.esp + 0x34u, c.eax);  // 00756160 mov [esp+0x34], eax
    c.eax = R32(c.ecx + 0x848u);  // 00756164 mov eax, [ecx+0x848]
    c.edx = c.esp + 0x20u;  // 0075616A lea edx, [esp+0x20]
    Push(c, c.edx);  // 0075616E push edx
    c.ecx = c.esp + 0x30u;  // 0075616F lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00756173 push ecx
    Push(c, c.eax);  // 00756174 push eax
    CallAt(c, R32(0x9226F8u), 0x0075617B);  // 00756175 call [0x009226F8]
    c.esp = c.esp + 0x18u;  // 0075617B add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 0075617E lea ecx, [esp+0x08]
    W8(c.esp + 0x40u, uint8_t(0x0u));  // 00756182 mov byte ptr [esp+0x40], 0x00
    CallAt(c, 0x0011D640, 0x0075618C);  // 00756187 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0075618C lea ecx, [esp+0x0C]
    W32(c.esp + 0x40u, c.esi);  // 00756190 mov [esp+0x40], esi
    CallAt(c, 0x0011D640, 0x00756199);  // 00756194 call 0x0011D640
    Push(c, 0x82DDA8u);  // 00756199 push 0x82DDA8
    c.ecx = c.esp + 0xCu;  // 0075619E lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x007561A7);  // 007561A2 call 0x0011EB50
    Push(c, 0x81FCF4u);  // 007561A7 push 0x81FCF4
    c.ecx = c.esp + 0x10u;  // 007561AC lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, 0x2u);  // 007561B0 mov dword ptr [esp+0x44], 0x02
    CallAt(c, 0x0011EB50, 0x007561BD);  // 007561B8 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 007561BD xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB60u));  // 007561C0 movss xmm1, dword ptr [0x0083EB60]
    Push(c, 0x0u);  // 007561C8 push 0x00
    Push(c, 0x0u);  // 007561CA push 0x00
    c.edx = c.esp + 0x10u;  // 007561CC lea edx, [esp+0x10]
    Push(c, c.edx);  // 007561D0 push edx
    c.eax = c.esp + 0x18u;  // 007561D1 lea eax, [esp+0x18]
    Push(c, c.eax);  // 007561D5 push eax
    W8(c.esp + 0x50u, uint8_t(0x3u));  // 007561D6 mov byte ptr [esp+0x50], 0x03
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 007561DB movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 007561E1 movss [esp+0x34], xmm1
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 007561E7 movss [esp+0x38], xmm0
    CallAt(c, R32(0x9221CCu), 0x007561F3);  // 007561ED call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 007561F3 add esp, 0x10
    if (c.eax == c.esi) {  // 007561F8 jnz 0x007561FC
        c.eax = 0u;  // 007561FA xor eax, eax
    }
    Push(c, c.eax);  // 007561FC push eax
    c.ecx = c.esp + 0x30u;  // 007561FD lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00756201 push ecx
    CallAt(c, R32(0x922AB8u), 0x00756208);  // 00756202 call [0x00922AB8]
    c.edx = R32(c.eax);  // 00756208 mov edx, [eax]
    W32(c.esp + 0x1Cu, c.edx);  // 0075620A mov [esp+0x1C], edx
    c.ecx = R32(c.eax + 0x4u);  // 0075620E mov ecx, [eax+0x04]
    W32(c.esp + 0x20u, c.ecx);  // 00756211 mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x8u);  // 00756215 mov edx, [eax+0x08]
    c.eax = R32(0x922030u);  // 00756218 mov eax, [0x00922030]
    Push(c, 0x1u);  // 0075621D push 0x01
    W32(c.esp + 0x28u, c.edx);  // 0075621F mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x908u);  // 00756223 mov eax, [eax+0x908]
    c.ecx = c.esp + 0x2Cu;  // 00756229 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0075622D push ecx
    c.edx = c.esp + 0x24u;  // 0075622E lea edx, [esp+0x24]
    Push(c, c.edx);  // 00756232 push edx
    Push(c, c.eax);  // 00756233 push eax
    CallAt(c, R32(0x9226F8u), 0x0075623A);  // 00756234 call [0x009226F8]
    c.esp = c.esp + 0x18u;  // 0075623A add esp, 0x18
    c.ecx = c.esp + 0xCu;  // 0075623D lea ecx, [esp+0x0C]
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 00756241 mov byte ptr [esp+0x40], 0x02
    CallAt(c, 0x0011D640, 0x0075624B);  // 00756246 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 0075624B lea ecx, [esp+0x08]
    W32(c.esp + 0x40u, c.esi);  // 0075624F mov [esp+0x40], esi
    CallAt(c, 0x0011D640, 0x00756258);  // 00756253 call 0x0011D640
    c.eax = R32(0x922030u);  // 00756258 mov eax, [0x00922030]
    if (c.eax != 0) {  // 0075625F jz 0x00756266
        c.ecx = c.eax + 0x4u;  // 00756261 lea ecx, [eax+0x04]
        goto loc_00756268;  // 00756264 jmp 0x00756268
    }
    c.ecx = 0u;  // 00756266 xor ecx, ecx
loc_00756268:
    Push(c, c.ecx);  // 00756268 push ecx
    c.ecx = R32(c.ecx);  // 00756269 mov ecx, [ecx]
    c.eax = c.esp;  // 0075626B mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0075626D mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 00756271 mov [eax], ecx
    CallAt(c, 0x0073EF00, 0x00756278);  // 00756273 call 0x0073EF00
    c.esp = c.esp + 0x4u;  // 00756278 add esp, 0x04
    Push(c, 0x83AE34u);  // 0075627B push 0x83AE34
    c.ecx = c.esp + 0x10u;  // 00756280 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00756289);  // 00756284 call 0x0011EB50
    Push(c, 0x5C578BA7u);  // 00756289 push 0x5C578BA7
    c.edx = c.esp + 0x10u;  // 0075628E lea edx, [esp+0x10]
    Push(c, c.edx);  // 00756292 push edx
    Push(c, 0x1u);  // 00756293 push 0x01
    W32(c.esp + 0x4Cu, 0x4u);  // 00756295 mov dword ptr [esp+0x4C], 0x04
    CallAt(c, R32(0x9222B0u), 0x007562A3);  // 0075629D call [0x009222B0]
    c.esp = c.esp + 0xCu;  // 007562A3 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 007562A6 lea ecx, [esp+0x0C]
    W32(c.esp + 0x40u, c.esi);  // 007562AA mov [esp+0x40], esi
    CallAt(c, 0x0011D640, 0x007562B3);  // 007562AE call 0x0011D640
    Push(c, 0x83AE34u);  // 007562B3 push 0x83AE34
    c.ecx = c.esp + 0x10u;  // 007562B8 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x007562C1);  // 007562BC call 0x0011EB50
    Push(c, 0x5C578BA5u);  // 007562C1 push 0x5C578BA5
    c.eax = c.esp + 0x10u;  // 007562C6 lea eax, [esp+0x10]
    Push(c, c.eax);  // 007562CA push eax
    Push(c, 0x2u);  // 007562CB push 0x02
    W32(c.esp + 0x4Cu, 0x5u);  // 007562CD mov dword ptr [esp+0x4C], 0x05
    CallAt(c, R32(0x9222B0u), 0x007562DB);  // 007562D5 call [0x009222B0]
    c.esp = c.esp + 0xCu;  // 007562DB add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 007562DE lea ecx, [esp+0x0C]
    W32(c.esp + 0x40u, c.esi);  // 007562E2 mov [esp+0x40], esi
    CallAt(c, 0x0011D640, 0x007562EB);  // 007562E6 call 0x0011D640
    Push(c, 0x83AE34u);  // 007562EB push 0x83AE34
    c.ecx = c.esp + 0x10u;  // 007562F0 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x007562F9);  // 007562F4 call 0x0011EB50
    Push(c, 0x8AF174EAu);  // 007562F9 push 0x8AF174EA
    c.ecx = c.esp + 0x10u;  // 007562FE lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00756302 push ecx
    Push(c, 0x3u);  // 00756303 push 0x03
    W32(c.esp + 0x4Cu, 0x6u);  // 00756305 mov dword ptr [esp+0x4C], 0x06
    CallAt(c, R32(0x9222B0u), 0x00756313);  // 0075630D call [0x009222B0]
    c.esp = c.esp + 0xCu;  // 00756313 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 00756316 lea ecx, [esp+0x0C]
    W32(c.esp + 0x40u, c.esi);  // 0075631A mov [esp+0x40], esi
    CallAt(c, 0x0011D640, 0x00756323);  // 0075631E call 0x0011D640
    c.eax = R32(0x922030u);  // 00756323 mov eax, [0x00922030]
    if (c.eax != 0) {  // 0075632A jz 0x00756331
        c.edi = c.eax + 0x4u;  // 0075632C lea edi, [eax+0x04]
        goto loc_00756333;  // 0075632F jmp 0x00756333
    }
    c.edi = 0u;  // 00756331 xor edi, edi
loc_00756333:
    Push(c, 0x81FD04u);  // 00756333 push 0x81FD04
    c.ecx = c.esp + 0x14u;  // 00756338 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00756341);  // 0075633C call 0x0011EB50
    c.edx = R32(c.edi);  // 00756341 mov edx, [edi]
    Push(c, c.eax);  // 00756343 push eax
    Push(c, c.ecx);  // 00756344 push ecx
    c.eax = c.esp;  // 00756345 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00756347 mov [esp+0x14], esp
    Push(c, 0x74A330u);  // 0075634B push 0x74A330
    Push(c, 0x0u);  // 00756350 push 0x00
    Push(c, 0x0u);  // 00756352 push 0x00
    Push(c, 0x0u);  // 00756354 push 0x00
    Push(c, 0x0u);  // 00756356 push 0x00
    W32(c.esp + 0x5Cu, 0x7u);  // 00756358 mov dword ptr [esp+0x5C], 0x07
    W32(c.eax, c.edx);  // 00756360 mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x00756367);  // 00756362 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 00756367 add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 0075636A lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, c.esi);  // 0075636E mov [esp+0x40], esi
    CallAt(c, 0x0011D640, 0x00756377);  // 00756372 call 0x0011D640
    Push(c, 0x82DDA8u);  // 00756377 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0075637C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00756385);  // 00756380 call 0x0011EB50
    Push(c, 0x81FD18u);  // 00756385 push 0x81FD18
    c.ecx = c.esp + 0xCu;  // 0075638A lea ecx, [esp+0x0C]
    W32(c.esp + 0x44u, 0x8u);  // 0075638E mov dword ptr [esp+0x44], 0x08
    CallAt(c, 0x0011EB50, 0x0075639B);  // 00756396 call 0x0011EB50
    Push(c, 0x0u);  // 0075639B push 0x00
    Push(c, 0x0u);  // 0075639D push 0x00
    c.eax = c.esp + 0x18u;  // 0075639F lea eax, [esp+0x18]
    Push(c, c.eax);  // 007563A3 push eax
    c.ecx = c.esp + 0x14u;  // 007563A4 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 007563A8 push ecx
    W8(c.esp + 0x50u, uint8_t(0x9u));  // 007563A9 mov byte ptr [esp+0x50], 0x09
    CallAt(c, R32(0x9221CCu), 0x007563B4);  // 007563AE call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 007563B4 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0xCu, c.eax);  // 007563B9 mov [esp+0x0C], eax
    if (ua == ub) {  // 007563BD jnz 0x007563C7
        W32(c.esp + 0xCu, 0x0u);  // 007563BF mov dword ptr [esp+0x0C], 0x00
    }
    c.eax = R32(0x922044u);  // 007563C7 mov eax, [0x00922044]
    c.edx = c.esp + 0xCu;  // 007563CC lea edx, [esp+0x0C]
    Push(c, c.edx);  // 007563D0 push edx
    Push(c, c.eax);  // 007563D1 push eax
    CallAt(c, R32(0x922618u), 0x007563D8);  // 007563D2 call [0x00922618]
    c.esp = c.esp + 0x8u;  // 007563D8 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 007563DB lea ecx, [esp+0x08]
    W8(c.esp + 0x40u, uint8_t(0x8u));  // 007563DF mov byte ptr [esp+0x40], 0x08
    CallAt(c, 0x0011D640, 0x007563E9);  // 007563E4 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 007563E9 lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, c.esi);  // 007563ED mov [esp+0x40], esi
    CallAt(c, 0x0011D640, 0x007563F6);  // 007563F1 call 0x0011D640
    Push(c, 0x81FD10u);  // 007563F6 push 0x81FD10
    c.ecx = c.esp + 0x14u;  // 007563FB lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00756404);  // 007563FF call 0x0011EB50
    Push(c, 0x0u);  // 00756404 push 0x00
    Push(c, 0x0u);  // 00756406 push 0x00
    Push(c, 0x0u);  // 00756408 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0075640A lea ecx, [esp+0x1C]
    Push(c, 0xEE2890D4u);  // 0075640E push 0xEE2890D4
    Push(c, c.ecx);  // 00756413 push ecx
    W32(c.esp + 0x54u, 0xAu);  // 00756414 mov dword ptr [esp+0x54], 0x0A
    CallAt(c, R32(0x9221C4u), 0x00756422);  // 0075641C call [0x009221C4]
    c.edx = R32(0x922030u);  // 00756422 mov edx, [0x00922030]
    c.esp = c.esp + 0x14u;  // 00756428 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0075642B lea ecx, [esp+0x10]
    W32(c.edx + 0x1D0u, c.eax);  // 0075642F mov [edx+0x1D0], eax
    W32(c.esp + 0x40u, c.esi);  // 00756435 mov [esp+0x40], esi
    CallAt(c, 0x0011D640, 0x0075643E);  // 00756439 call 0x0011D640
    Push(c, 0x3DCCCCCDu);  // 0075643E push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00756448);  // 00756443 call 0x0011E4F0
    c.eax = R32(0x922030u);  // 00756448 mov eax, [0x00922030]
    W8(c.eax + 0x997u, uint8_t(0x1u));  // 0075644D mov byte ptr [eax+0x997], 0x01
    c.ecx = R32(0x922030u);  // 00756454 mov ecx, [0x00922030]
    W8(c.ecx + 0x894u, uint8_t(0x1u));  // 0075645A mov byte ptr [ecx+0x894], 0x01
    c.edx = R32(0x922030u);  // 00756461 mov edx, [0x00922030]
    c.esi = R32(c.edx + 0x4u);  // 00756467 mov esi, [edx+0x04]
    Push(c, 0xCu);  // 0075646A push 0x0C
    CallAt(c, R32(0x922928u), 0x00756472);  // 0075646C call [0x00922928]
    c.esp = c.esp + 0x8u;  // 00756472 add esp, 0x08
    if (c.eax != 0) {  // 00756477 jz 0x0075648B
        W32(c.eax, 0x7F5BA0u);  // 00756479 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x755AE0u);  // 0075647F mov dword ptr [eax+0x04], 0x755AE0
        W32(c.eax + 0x8u, c.esi);  // 00756486 mov [eax+0x08], esi
        goto loc_0075648D;  // 00756489 jmp 0x0075648D
    }
    c.eax = 0u;  // 0075648B xor eax, eax
loc_0075648D:
    Push(c, 0x0u);  // 0075648D push 0x00
    Push(c, c.eax);  // 0075648F push eax
    Push(c, c.esi);  // 00756490 push esi
    Push(c, 0x0u);  // 00756491 push 0x00
    Push(c, 0x0u);  // 00756493 push 0x00
    Push(c, 0x0u);  // 00756495 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0075649D);  // 00756497 call [0x0092216C]
    c.eax = R32(0x922030u);  // 0075649D mov eax, [0x00922030]
    c.esp = c.esp + 0x18u;  // 007564A2 add esp, 0x18
    if (c.eax != 0) {  // 007564A7 jz 0x007564AE
        c.eax = c.eax + 0x4u;  // 007564A9 add eax, 0x04
        goto loc_007564B0;  // 007564AC jmp 0x007564B0
    }
    c.eax = 0u;  // 007564AE xor eax, eax
loc_007564B0:
    c.esi = R32(c.eax);  // 007564B0 mov esi, [eax]
    Push(c, 0xCu);  // 007564B2 push 0x0C
    CallAt(c, R32(0x922928u), 0x007564BA);  // 007564B4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007564BA add esp, 0x04
    if (c.eax != 0) {  // 007564BF jz 0x007564D3
        W32(c.eax, 0x7F5BA0u);  // 007564C1 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x751EF0u);  // 007564C7 mov dword ptr [eax+0x04], 0x751EF0
        W32(c.eax + 0x8u, c.esi);  // 007564CE mov [eax+0x08], esi
        goto loc_007564D5;  // 007564D1 jmp 0x007564D5
    }
    c.eax = 0u;  // 007564D3 xor eax, eax
loc_007564D5:
    Push(c, 0x0u);  // 007564D5 push 0x00
    Push(c, c.eax);  // 007564D7 push eax
    Push(c, c.esi);  // 007564D8 push esi
    Push(c, 0x0u);  // 007564D9 push 0x00
    Push(c, 0x0u);  // 007564DB push 0x00
    Push(c, 0x0u);  // 007564DD push 0x00
    CallAt(c, R32(0x92216Cu), 0x007564E5);  // 007564DF call [0x0092216C]
    c.ecx = R32(c.esp + 0x50u);  // 007564E5 mov ecx, [esp+0x50]
    c.esp = c.esp + 0x18u;  // 007564E9 add esp, 0x18
    c.edi = Pop(c);  // 007564EC pop edi
    W32(c.fs_base, c.ecx);  // 007564ED mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 007564F4 pop esi
    c.esp = c.esp + 0x3Cu;  // 007564F5 add esp, 0x3C
    return Ret(c);  // 007564F8 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00752A90) { decomp::BroLvl_eiledorf_LastBunkerChain4_WaitOnObject_752A90(ctx); }
DECOMP_FUNC(00753A50) { decomp::BroLvl_eiledorf_NorthTrenchChain8_WaitOnObject_753A50(ctx); }
DECOMP_FUNC(00756030) { decomp::BroLvl_eiledorf_PreCommChain_2_WaitOnObject_756030(ctx); }
