// script / OMAHEACH mission section, agent 2 round 31: omaheach level script functions that do not reach a script wait
// and have no twin decompiled before (one per shape: the lead generates the identical copies in other sections),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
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

// BroLvl_omaheach_AddObjectivesWithPositions (006A9AE0): calls DynArray_Reserve12_PROLOGUE (4 times), DynArray_Reserve12_PROLOGUE ("active"), the script interface's GScr_ObjectiveAddLocalizedWithPosition, the script interface's GScr_ObjectiveCurrent, DynArray_Reserve12_PROLOGUE ("active"), the script interface's GScr_ObjectiveAddWithPosition, the script interface's Scr_SetObjectiveState ("current"), DynArray_Reserve12_PROLOGUE ("active"), the script interface's GScr_ObjectiveAddWithPosition, the script interface's Scr_SetObjectiveState ("current"), DynArray_Reserve12_PROLOGUE ("active"), the script interface's GScr_ObjectiveAddWithPosition, the script interface's Scr_SetObjectiveState ("current"), DynArray_Reserve12_PROLOGUE ("active"), the script interface's GScr_ObjectiveAddWithPosition, the script interface's Scr_SetObjectiveState ("current"); in an SEH frame, its script strings released
void BroLvl_omaheach_AddObjectivesWithPositions(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006A9AE0 push 0xFFFFFFFF
    Push(c, 0x35D1FCu);  // 006A9AE2 push 0x35D1FC
    c.eax = R32(c.fs_base);  // 006A9AE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006A9AED push eax
    W32(c.fs_base, c.esp);  // 006A9AEE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 006A9AF5 sub esp, 0x18
    LoadSS(c, 0, R32(0x817700u));  // 006A9AF8 movss xmm0, dword ptr [0x00817700]
    Push(c, c.ebx);  // 006A9B00 push ebx
    Push(c, c.esi);  // 006A9B01 push esi
    c.esi = R32(0x921F94u);  // 006A9B02 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0x980u);  // 006A9B08 mov eax, [esi+0x980]
    c.esi = c.esi + 0x978u;  // 006A9B0E add esi, 0x978
    ua = c.eax;
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 006A9B16 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x8176FCu));  // 006A9B1C movss xmm0, dword ptr [0x008176FC]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 006A9B24 movss [esp+0x18], xmm0
    c.xmm[0] = X86Xmm{};  // 006A9B2A xorps xmm0, xmm0
    Push(c, c.edi);  // 006A9B2D push edi
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 006A9B2E movss [esp+0x20], xmm0
    c.ebx = 0x1u;  // 006A9B34 mov ebx, 0x01
    if (int32_t(ua) == 0) {  // 006A9B39 jnbe 0x006A9B45
        Push(c, 0x4u);  // 006A9B3B push 0x04
        Push(c, c.ebx);  // 006A9B3D push ebx
        c.ecx = c.esi;  // 006A9B3E mov ecx, esi
        CallAt(c, 0x0045CDE0, 0x006A9B45);  // 006A9B40 call 0x0045CDE0
    }
    c.eax = R32(c.esi);  // 006A9B45 mov eax, [esi]
    c.ecx = R32(c.esp + 0x18u);  // 006A9B47 mov ecx, [esp+0x18]
    c.edx = R32(c.esp + 0x1Cu);  // 006A9B4B mov edx, [esp+0x1C]
    LoadSS(c, 0, R32(0x817700u));  // 006A9B4F movss xmm0, dword ptr [0x00817700]
    W32(c.eax, c.ecx);  // 006A9B57 mov [eax], ecx
    c.ecx = R32(c.esp + 0x20u);  // 006A9B59 mov ecx, [esp+0x20]
    W32(c.eax + 0x4u, c.edx);  // 006A9B5D mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 006A9B60 mov [eax+0x08], ecx
    c.esi = R32(0x921F94u);  // 006A9B63 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0x980u);  // 006A9B69 mov eax, [esi+0x980]
    c.esi = c.esi + 0x978u;  // 006A9B6F add esi, 0x978
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 006A9B77 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x8176F8u));  // 006A9B7D movss xmm0, dword ptr [0x008176F8]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 006A9B85 movss [esp+0x1C], xmm0
    c.xmm[0] = X86Xmm{};  // 006A9B8B xorps xmm0, xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 006A9B8E movss [esp+0x20], xmm0
    if (ua <= ub) {  // 006A9B94 jnbe 0x006A9BA1
        Push(c, 0x5u);  // 006A9B96 push 0x05
        Push(c, 0x2u);  // 006A9B98 push 0x02
        c.ecx = c.esi;  // 006A9B9A mov ecx, esi
        CallAt(c, 0x0045CDE0, 0x006A9BA1);  // 006A9B9C call 0x0045CDE0
    }
    c.eax = R32(c.esi);  // 006A9BA1 mov eax, [esi]
    c.edx = R32(c.esp + 0x18u);  // 006A9BA3 mov edx, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 006A9BA7 mov ecx, [esp+0x1C]
    LoadSS(c, 0, R32(0x8176F4u));  // 006A9BAB movss xmm0, dword ptr [0x008176F4]
    c.eax = c.eax + 0xCu;  // 006A9BB3 add eax, 0x0C
    W32(c.eax, c.edx);  // 006A9BB6 mov [eax], edx
    c.edx = R32(c.esp + 0x20u);  // 006A9BB8 mov edx, [esp+0x20]
    W32(c.eax + 0x4u, c.ecx);  // 006A9BBC mov [eax+0x04], ecx
    W32(c.eax + 0x8u, c.edx);  // 006A9BBF mov [eax+0x08], edx
    c.esi = R32(0x921F94u);  // 006A9BC2 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0x980u);  // 006A9BC8 mov eax, [esi+0x980]
    c.esi = c.esi + 0x978u;  // 006A9BCE add esi, 0x978
    ua = c.eax; ub = 0x2u;
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 006A9BD7 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x7F77E4u));  // 006A9BDD movss xmm0, dword ptr [0x007F77E4]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 006A9BE5 movss [esp+0x1C], xmm0
    c.xmm[0] = X86Xmm{};  // 006A9BEB xorps xmm0, xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 006A9BEE movss [esp+0x20], xmm0
    if (ua <= ub) {  // 006A9BF4 jnbe 0x006A9C01
        Push(c, 0x6u);  // 006A9BF6 push 0x06
        Push(c, 0x3u);  // 006A9BF8 push 0x03
        c.ecx = c.esi;  // 006A9BFA mov ecx, esi
        CallAt(c, 0x0045CDE0, 0x006A9C01);  // 006A9BFC call 0x0045CDE0
    }
    c.eax = R32(c.esi);  // 006A9C01 mov eax, [esi]
    c.ecx = R32(c.esp + 0x18u);  // 006A9C03 mov ecx, [esp+0x18]
    c.edx = R32(c.esp + 0x1Cu);  // 006A9C07 mov edx, [esp+0x1C]
    LoadSS(c, 0, R32(0x8176F0u));  // 006A9C0B movss xmm0, dword ptr [0x008176F0]
    c.eax = c.eax + 0x18u;  // 006A9C13 add eax, 0x18
    W32(c.eax, c.ecx);  // 006A9C16 mov [eax], ecx
    c.ecx = R32(c.esp + 0x20u);  // 006A9C18 mov ecx, [esp+0x20]
    W32(c.eax + 0x4u, c.edx);  // 006A9C1C mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 006A9C1F mov [eax+0x08], ecx
    c.esi = R32(0x921F94u);  // 006A9C22 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0x980u);  // 006A9C28 mov eax, [esi+0x980]
    c.esi = c.esi + 0x978u;  // 006A9C2E add esi, 0x978
    ua = c.eax; ub = 0x3u;
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 006A9C37 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x8176ECu));  // 006A9C3D movss xmm0, dword ptr [0x008176EC]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 006A9C45 movss [esp+0x1C], xmm0
    c.xmm[0] = X86Xmm{};  // 006A9C4B xorps xmm0, xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 006A9C4E movss [esp+0x20], xmm0
    if (ua <= ub) {  // 006A9C54 jnbe 0x006A9C61
        Push(c, 0x7u);  // 006A9C56 push 0x07
        Push(c, 0x4u);  // 006A9C58 push 0x04
        c.ecx = c.esi;  // 006A9C5A mov ecx, esi
        CallAt(c, 0x0045CDE0, 0x006A9C61);  // 006A9C5C call 0x0045CDE0
    }
    c.eax = R32(c.esi);  // 006A9C61 mov eax, [esi]
    c.edx = R32(c.esp + 0x18u);  // 006A9C63 mov edx, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 006A9C67 mov ecx, [esp+0x1C]
    c.eax = c.eax + 0x24u;  // 006A9C6B add eax, 0x24
    W32(c.eax, c.edx);  // 006A9C6E mov [eax], edx
    c.edx = R32(c.esp + 0x20u);  // 006A9C70 mov edx, [esp+0x20]
    W32(c.eax + 0x4u, c.ecx);  // 006A9C74 mov [eax+0x04], ecx
    Push(c, 0x83AECCu);  // 006A9C77 push 0x83AECC
    c.ecx = c.esp + 0x10u;  // 006A9C7C lea ecx, [esp+0x10]
    W32(c.eax + 0x8u, c.edx);  // 006A9C80 mov [eax+0x08], edx
    CallAt(c, 0x0011EB50, 0x006A9C88);  // 006A9C83 call 0x0011EB50
    c.esi = R32(0x921F94u);  // 006A9C88 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0x980u);  // 006A9C8E mov eax, [esi+0x980]
    c.esi = c.esi + 0x978u;  // 006A9C94 add esi, 0x978
    ua = c.eax;
    W32(c.esp + 0x2Cu, 0x0u);  // 006A9C9C mov dword ptr [esp+0x2C], 0x00
    if (int32_t(ua) == 0) {  // 006A9CA4 jnbe 0x006A9CB0
        Push(c, 0x4u);  // 006A9CA6 push 0x04
        Push(c, c.ebx);  // 006A9CA8 push ebx
        c.ecx = c.esi;  // 006A9CA9 mov ecx, esi
        CallAt(c, 0x0045CDE0, 0x006A9CB0);  // 006A9CAB call 0x0045CDE0
    }
    c.eax = R32(c.esi);  // 006A9CB0 mov eax, [esi]
    c.edx = R32(c.eax);  // 006A9CB2 mov edx, [eax]
    c.ecx = R32(0x921F94u);  // 006A9CB4 mov ecx, [0x00921F94]
    c.ecx = R32(c.ecx + 0x850u);  // 006A9CBA mov ecx, [ecx+0x850]
    W32(c.esp + 0x18u, c.edx);  // 006A9CC0 mov [esp+0x18], edx
    c.edx = R32(c.eax + 0x4u);  // 006A9CC4 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006A9CC7 mov eax, [eax+0x08]
    W32(c.esp + 0x1Cu, c.edx);  // 006A9CCA mov [esp+0x1C], edx
    c.edx = c.esp + 0x18u;  // 006A9CCE lea edx, [esp+0x18]
    Push(c, c.edx);  // 006A9CD2 push edx
    W32(c.esp + 0x24u, c.eax);  // 006A9CD3 mov [esp+0x24], eax
    Push(c, 0xE66F965u);  // 006A9CD7 push 0xE66F965
    c.eax = c.esp + 0x14u;  // 006A9CDC lea eax, [esp+0x14]
    Push(c, c.eax);  // 006A9CE0 push eax
    Push(c, c.ecx);  // 006A9CE1 push ecx
    CallAt(c, R32(0x9222B4u), 0x006A9CE8);  // 006A9CE2 call [0x009222B4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 006A9CE8 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 006A9CEB add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 006A9CEE lea ecx, [esp+0x0C]
    W32(c.esp + 0x2Cu, c.edi);  // 006A9CF2 mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x006A9CFB);  // 006A9CF6 call 0x0011D640
    c.ecx = R32(0x921F94u);  // 006A9CFB mov ecx, [0x00921F94]
    c.eax = R32(c.ecx + 0x850u);  // 006A9D01 mov eax, [ecx+0x850]
    Push(c, c.eax);  // 006A9D07 push eax
    CallAt(c, R32(0x9222D0u), 0x006A9D0E);  // 006A9D08 call [0x009222D0]
    c.esp = c.esp + 0x4u;  // 006A9D0E add esp, 0x04
    Push(c, 0x82DFEBu);  // 006A9D11 push 0x82DFEB
    c.ecx = c.esp + 0x14u;  // 006A9D16 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006A9D1F);  // 006A9D1A call 0x0011EB50
    Push(c, 0x83AECCu);  // 006A9D1F push 0x83AECC
    c.ecx = c.esp + 0x10u;  // 006A9D24 lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.ebx);  // 006A9D28 mov [esp+0x30], ebx
    CallAt(c, 0x0011EB50, 0x006A9D31);  // 006A9D2C call 0x0011EB50
    c.esi = R32(0x921F94u);  // 006A9D31 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0x980u);  // 006A9D37 mov eax, [esi+0x980]
    c.esi = c.esi + 0x978u;  // 006A9D3D add esi, 0x978
    ua = c.eax;
    W8(c.esp + 0x2Cu, uint8_t(0x2u));  // 006A9D45 mov byte ptr [esp+0x2C], 0x02
    if (int32_t(ua) == 0) {  // 006A9D4A jnbe 0x006A9D56
        Push(c, 0x4u);  // 006A9D4C push 0x04
        Push(c, c.ebx);  // 006A9D4E push ebx
        c.ecx = c.esi;  // 006A9D4F mov ecx, esi
        CallAt(c, 0x0045CDE0, 0x006A9D56);  // 006A9D51 call 0x0045CDE0
    }
    c.eax = R32(c.esi);  // 006A9D56 mov eax, [esi]
    c.edx = R32(0x921F94u);  // 006A9D58 mov edx, [0x00921F94]
    c.ecx = R32(c.edx + 0x850u);  // 006A9D5E mov ecx, [edx+0x850]
    c.edx = R32(c.eax);  // 006A9D64 mov edx, [eax]
    W32(c.esp + 0x18u, c.edx);  // 006A9D66 mov [esp+0x18], edx
    c.edx = R32(c.eax + 0x4u);  // 006A9D6A mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006A9D6D mov eax, [eax+0x08]
    W32(c.esp + 0x1Cu, c.edx);  // 006A9D70 mov [esp+0x1C], edx
    c.edx = c.esp + 0x18u;  // 006A9D74 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006A9D78 push edx
    W32(c.esp + 0x24u, c.eax);  // 006A9D79 mov [esp+0x24], eax
    c.eax = c.esp + 0x14u;  // 006A9D7D lea eax, [esp+0x14]
    Push(c, c.eax);  // 006A9D81 push eax
    c.edx = c.esp + 0x14u;  // 006A9D82 lea edx, [esp+0x14]
    c.ecx = c.ecx + 1u;  // 006A9D86 inc ecx
    Push(c, c.edx);  // 006A9D87 push edx
    Push(c, c.ecx);  // 006A9D88 push ecx
    CallAt(c, R32(0x9222ACu), 0x006A9D8F);  // 006A9D89 call [0x009222AC]
    c.esp = c.esp + 0x10u;  // 006A9D8F add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 006A9D92 lea ecx, [esp+0x0C]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 006A9D96 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x006A9D9F);  // 006A9D9A call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006A9D9F lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.edi);  // 006A9DA3 mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x006A9DAC);  // 006A9DA7 call 0x0011D640
    Push(c, 0x83AE6Cu);  // 006A9DAC push 0x83AE6C
    c.ecx = c.esp + 0x14u;  // 006A9DB1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006A9DBA);  // 006A9DB5 call 0x0011EB50
    c.eax = R32(0x921F94u);  // 006A9DBA mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x850u);  // 006A9DBF mov eax, [eax+0x850]
    c.ecx = c.esp + 0x10u;  // 006A9DC5 lea ecx, [esp+0x10]
    c.eax = c.eax + 1u;  // 006A9DC9 inc eax
    Push(c, c.ecx);  // 006A9DCA push ecx
    Push(c, c.eax);  // 006A9DCB push eax
    W32(c.esp + 0x34u, 0x3u);  // 006A9DCC mov dword ptr [esp+0x34], 0x03
    CallAt(c, R32(0x9222BCu), 0x006A9DDA);  // 006A9DD4 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 006A9DDA add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006A9DDD lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.edi);  // 006A9DE1 mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x006A9DEA);  // 006A9DE5 call 0x0011D640
    Push(c, 0x82DFEBu);  // 006A9DEA push 0x82DFEB
    c.ecx = c.esp + 0x10u;  // 006A9DEF lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006A9DF8);  // 006A9DF3 call 0x0011EB50
    Push(c, 0x83AECCu);  // 006A9DF8 push 0x83AECC
    c.ecx = c.esp + 0x14u;  // 006A9DFD lea ecx, [esp+0x14]
    W32(c.esp + 0x30u, 0x4u);  // 006A9E01 mov dword ptr [esp+0x30], 0x04
    CallAt(c, 0x0011EB50, 0x006A9E0E);  // 006A9E09 call 0x0011EB50
    c.esi = R32(0x921F94u);  // 006A9E0E mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0x980u);  // 006A9E14 mov eax, [esi+0x980]
    c.esi = c.esi + 0x978u;  // 006A9E1A add esi, 0x978
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x2Cu, uint8_t(0x5u));  // 006A9E22 mov byte ptr [esp+0x2C], 0x05
    if (ua <= ub) {  // 006A9E27 jnbe 0x006A9E34
        Push(c, 0x5u);  // 006A9E29 push 0x05
        Push(c, 0x2u);  // 006A9E2B push 0x02
        c.ecx = c.esi;  // 006A9E2D mov ecx, esi
        CallAt(c, 0x0045CDE0, 0x006A9E34);  // 006A9E2F call 0x0045CDE0
    }
    c.eax = R32(c.esi);  // 006A9E34 mov eax, [esi]
    c.edx = R32(0x921F94u);  // 006A9E36 mov edx, [0x00921F94]
    c.ecx = R32(c.edx + 0x850u);  // 006A9E3C mov ecx, [edx+0x850]
    c.edx = R32(c.eax + 0xCu);  // 006A9E42 mov edx, [eax+0x0C]
    c.eax = c.eax + 0xCu;  // 006A9E45 add eax, 0x0C
    W32(c.esp + 0x18u, c.edx);  // 006A9E48 mov [esp+0x18], edx
    c.edx = R32(c.eax + 0x4u);  // 006A9E4C mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006A9E4F mov eax, [eax+0x08]
    W32(c.esp + 0x1Cu, c.edx);  // 006A9E52 mov [esp+0x1C], edx
    c.edx = c.esp + 0x18u;  // 006A9E56 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006A9E5A push edx
    W32(c.esp + 0x24u, c.eax);  // 006A9E5B mov [esp+0x24], eax
    c.eax = c.esp + 0x10u;  // 006A9E5F lea eax, [esp+0x10]
    Push(c, c.eax);  // 006A9E63 push eax
    c.edx = c.esp + 0x18u;  // 006A9E64 lea edx, [esp+0x18]
    c.ecx = c.ecx + 0x2u;  // 006A9E68 add ecx, 0x02
    Push(c, c.edx);  // 006A9E6B push edx
    Push(c, c.ecx);  // 006A9E6C push ecx
    CallAt(c, R32(0x9222ACu), 0x006A9E73);  // 006A9E6D call [0x009222AC]
    c.esp = c.esp + 0x10u;  // 006A9E73 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006A9E76 lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t(0x4u));  // 006A9E7A mov byte ptr [esp+0x2C], 0x04
    CallAt(c, 0x0011D640, 0x006A9E84);  // 006A9E7F call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 006A9E84 lea ecx, [esp+0x0C]
    W32(c.esp + 0x2Cu, c.edi);  // 006A9E88 mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x006A9E91);  // 006A9E8C call 0x0011D640
    Push(c, 0x83AE6Cu);  // 006A9E91 push 0x83AE6C
    c.ecx = c.esp + 0x14u;  // 006A9E96 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006A9E9F);  // 006A9E9A call 0x0011EB50
    c.eax = R32(0x921F94u);  // 006A9E9F mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x850u);  // 006A9EA4 mov eax, [eax+0x850]
    c.ecx = c.esp + 0x10u;  // 006A9EAA lea ecx, [esp+0x10]
    c.eax = c.eax + 0x2u;  // 006A9EAE add eax, 0x02
    Push(c, c.ecx);  // 006A9EB1 push ecx
    Push(c, c.eax);  // 006A9EB2 push eax
    W32(c.esp + 0x34u, 0x6u);  // 006A9EB3 mov dword ptr [esp+0x34], 0x06
    CallAt(c, R32(0x9222BCu), 0x006A9EC1);  // 006A9EBB call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 006A9EC1 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006A9EC4 lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.edi);  // 006A9EC8 mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x006A9ED1);  // 006A9ECC call 0x0011D640
    Push(c, 0x82DFEBu);  // 006A9ED1 push 0x82DFEB
    c.ecx = c.esp + 0x10u;  // 006A9ED6 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006A9EDF);  // 006A9EDA call 0x0011EB50
    Push(c, 0x83AECCu);  // 006A9EDF push 0x83AECC
    c.ecx = c.esp + 0x14u;  // 006A9EE4 lea ecx, [esp+0x14]
    W32(c.esp + 0x30u, 0x7u);  // 006A9EE8 mov dword ptr [esp+0x30], 0x07
    CallAt(c, 0x0011EB50, 0x006A9EF5);  // 006A9EF0 call 0x0011EB50
    c.esi = R32(0x921F94u);  // 006A9EF5 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0x980u);  // 006A9EFB mov eax, [esi+0x980]
    c.esi = c.esi + 0x978u;  // 006A9F01 add esi, 0x978
    ua = c.eax; ub = 0x2u;
    W8(c.esp + 0x2Cu, uint8_t(0x8u));  // 006A9F0A mov byte ptr [esp+0x2C], 0x08
    if (ua <= ub) {  // 006A9F0F jnbe 0x006A9F1C
        Push(c, 0x6u);  // 006A9F11 push 0x06
        Push(c, 0x3u);  // 006A9F13 push 0x03
        c.ecx = c.esi;  // 006A9F15 mov ecx, esi
        CallAt(c, 0x0045CDE0, 0x006A9F1C);  // 006A9F17 call 0x0045CDE0
    }
    c.eax = R32(c.esi);  // 006A9F1C mov eax, [esi]
    c.edx = R32(0x921F94u);  // 006A9F1E mov edx, [0x00921F94]
    c.ecx = R32(c.edx + 0x850u);  // 006A9F24 mov ecx, [edx+0x850]
    c.edx = R32(c.eax + 0x18u);  // 006A9F2A mov edx, [eax+0x18]
    c.eax = c.eax + 0x18u;  // 006A9F2D add eax, 0x18
    W32(c.esp + 0x18u, c.edx);  // 006A9F30 mov [esp+0x18], edx
    c.edx = R32(c.eax + 0x4u);  // 006A9F34 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006A9F37 mov eax, [eax+0x08]
    W32(c.esp + 0x1Cu, c.edx);  // 006A9F3A mov [esp+0x1C], edx
    c.edx = c.esp + 0x18u;  // 006A9F3E lea edx, [esp+0x18]
    Push(c, c.edx);  // 006A9F42 push edx
    W32(c.esp + 0x24u, c.eax);  // 006A9F43 mov [esp+0x24], eax
    c.eax = c.esp + 0x10u;  // 006A9F47 lea eax, [esp+0x10]
    Push(c, c.eax);  // 006A9F4B push eax
    c.edx = c.esp + 0x18u;  // 006A9F4C lea edx, [esp+0x18]
    c.ecx = c.ecx + 0x3u;  // 006A9F50 add ecx, 0x03
    Push(c, c.edx);  // 006A9F53 push edx
    Push(c, c.ecx);  // 006A9F54 push ecx
    CallAt(c, R32(0x9222ACu), 0x006A9F5B);  // 006A9F55 call [0x009222AC]
    c.esp = c.esp + 0x10u;  // 006A9F5B add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006A9F5E lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t(0x7u));  // 006A9F62 mov byte ptr [esp+0x2C], 0x07
    CallAt(c, 0x0011D640, 0x006A9F6C);  // 006A9F67 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 006A9F6C lea ecx, [esp+0x0C]
    W32(c.esp + 0x2Cu, c.edi);  // 006A9F70 mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x006A9F79);  // 006A9F74 call 0x0011D640
    Push(c, 0x83AE6Cu);  // 006A9F79 push 0x83AE6C
    c.ecx = c.esp + 0x14u;  // 006A9F7E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006A9F87);  // 006A9F82 call 0x0011EB50
    c.eax = R32(0x921F94u);  // 006A9F87 mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x850u);  // 006A9F8C mov eax, [eax+0x850]
    c.ecx = c.esp + 0x10u;  // 006A9F92 lea ecx, [esp+0x10]
    c.eax = c.eax + 0x3u;  // 006A9F96 add eax, 0x03
    Push(c, c.ecx);  // 006A9F99 push ecx
    Push(c, c.eax);  // 006A9F9A push eax
    W32(c.esp + 0x34u, 0x9u);  // 006A9F9B mov dword ptr [esp+0x34], 0x09
    CallAt(c, R32(0x9222BCu), 0x006A9FA9);  // 006A9FA3 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 006A9FA9 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006A9FAC lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.edi);  // 006A9FB0 mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x006A9FB9);  // 006A9FB4 call 0x0011D640
    Push(c, 0x82DFEBu);  // 006A9FB9 push 0x82DFEB
    c.ecx = c.esp + 0x10u;  // 006A9FBE lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006A9FC7);  // 006A9FC2 call 0x0011EB50
    c.ebx = 0xAu;  // 006A9FC7 mov ebx, 0x0A
    Push(c, 0x83AECCu);  // 006A9FCC push 0x83AECC
    c.ecx = c.esp + 0x14u;  // 006A9FD1 lea ecx, [esp+0x14]
    W32(c.esp + 0x30u, c.ebx);  // 006A9FD5 mov [esp+0x30], ebx
    CallAt(c, 0x0011EB50, 0x006A9FDE);  // 006A9FD9 call 0x0011EB50
    c.esi = R32(0x921F94u);  // 006A9FDE mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0x980u);  // 006A9FE4 mov eax, [esi+0x980]
    c.esi = c.esi + 0x978u;  // 006A9FEA add esi, 0x978
    ua = c.eax; ub = 0x3u;
    W8(c.esp + 0x2Cu, uint8_t(0xBu));  // 006A9FF3 mov byte ptr [esp+0x2C], 0x0B
    if (ua <= ub) {  // 006A9FF8 jnbe 0x006AA005
        Push(c, 0x7u);  // 006A9FFA push 0x07
        Push(c, 0x4u);  // 006A9FFC push 0x04
        c.ecx = c.esi;  // 006A9FFE mov ecx, esi
        CallAt(c, 0x0045CDE0, 0x006AA005);  // 006AA000 call 0x0045CDE0
    }
    c.eax = R32(c.esi);  // 006AA005 mov eax, [esi]
    c.edx = R32(0x921F94u);  // 006AA007 mov edx, [0x00921F94]
    c.ecx = R32(c.edx + 0x850u);  // 006AA00D mov ecx, [edx+0x850]
    c.edx = R32(c.eax + 0x24u);  // 006AA013 mov edx, [eax+0x24]
    c.eax = c.eax + 0x24u;  // 006AA016 add eax, 0x24
    W32(c.esp + 0x18u, c.edx);  // 006AA019 mov [esp+0x18], edx
    c.edx = R32(c.eax + 0x4u);  // 006AA01D mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006AA020 mov eax, [eax+0x08]
    W32(c.esp + 0x1Cu, c.edx);  // 006AA023 mov [esp+0x1C], edx
    c.edx = c.esp + 0x18u;  // 006AA027 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006AA02B push edx
    W32(c.esp + 0x24u, c.eax);  // 006AA02C mov [esp+0x24], eax
    c.eax = c.esp + 0x10u;  // 006AA030 lea eax, [esp+0x10]
    Push(c, c.eax);  // 006AA034 push eax
    c.edx = c.esp + 0x18u;  // 006AA035 lea edx, [esp+0x18]
    c.ecx = c.ecx + 0x4u;  // 006AA039 add ecx, 0x04
    Push(c, c.edx);  // 006AA03C push edx
    Push(c, c.ecx);  // 006AA03D push ecx
    CallAt(c, R32(0x9222ACu), 0x006AA044);  // 006AA03E call [0x009222AC]
    c.esp = c.esp + 0x10u;  // 006AA044 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006AA047 lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 006AA04B mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x006AA054);  // 006AA04F call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 006AA054 lea ecx, [esp+0x0C]
    W32(c.esp + 0x2Cu, c.edi);  // 006AA058 mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x006AA061);  // 006AA05C call 0x0011D640
    Push(c, 0x83AE6Cu);  // 006AA061 push 0x83AE6C
    c.ecx = c.esp + 0x18u;  // 006AA066 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006AA06F);  // 006AA06A call 0x0011EB50
    c.eax = R32(0x921F94u);  // 006AA06F mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x850u);  // 006AA074 mov eax, [eax+0x850]
    c.ecx = c.esp + 0x14u;  // 006AA07A lea ecx, [esp+0x14]
    c.eax = c.eax + 0x4u;  // 006AA07E add eax, 0x04
    Push(c, c.ecx);  // 006AA081 push ecx
    Push(c, c.eax);  // 006AA082 push eax
    W32(c.esp + 0x34u, 0xCu);  // 006AA083 mov dword ptr [esp+0x34], 0x0C
    CallAt(c, R32(0x9222BCu), 0x006AA091);  // 006AA08B call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 006AA091 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 006AA094 lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, c.edi);  // 006AA098 mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x006AA0A1);  // 006AA09C call 0x0011D640
    c.ecx = R32(c.esp + 0x24u);  // 006AA0A1 mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 006AA0A5 pop edi
    c.esi = Pop(c);  // 006AA0A6 pop esi
    c.ebx = Pop(c);  // 006AA0A7 pop ebx
    W32(c.fs_base, c.ecx);  // 006AA0A8 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x24u;  // 006AA0AF add esp, 0x24
    return Ret(c);  // 006AA0B2 ret
}

// BroLvl_omaha_beach_SetupWehrmachtActors (006AAAA0): calls Scr_GetEntArray ("actor_omaha_wehrmacht_kar98"), DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize, the script interface's ScrEnt_GetHealth, DynArray_Resize, the script interface's GScr_DoDamage, Scr_GetEntArray ("actor_omaha_wehrmacht_mp44"), DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize, the script interface's ScrEnt_GetHealth, DynArray_Resize, the script interface's GScr_DoDamage, Scr_GetEntArray ("actor_omaha_wehrmacht_panzerschreck"), DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize, the script interface's ScrEnt_GetHealth, DynArray_Resize, the script interface's GScr_DoDamage, Scr_Free (3 times); sets to 1 the byte +0x4C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_omaha_beach_SetupWehrmachtActors(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006AAAA0 push 0xFFFFFFFF
    Push(c, 0x35D2F2u);  // 006AAAA2 push 0x35D2F2
    c.eax = R32(c.fs_base);  // 006AAAA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006AAAAD push eax
    W32(c.fs_base, c.esp);  // 006AAAAE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 006AAAB5 sub esp, 0x34
    Push(c, c.ebx);  // 006AAAB8 push ebx
    Push(c, c.ebp);  // 006AAAB9 push ebp
    c.ebx = 0u;  // 006AAABA xor ebx, ebx
    Push(c, c.esi);  // 006AAABC push esi
    Push(c, c.edi);  // 006AAABD push edi
    W32(c.esp + 0x2Cu, c.ebx);  // 006AAABE mov [esp+0x2C], ebx
    W32(c.esp + 0x30u, c.ebx);  // 006AAAC2 mov [esp+0x30], ebx
    W32(c.esp + 0x34u, c.ebx);  // 006AAAC6 mov [esp+0x34], ebx
    W32(c.esp + 0x4Cu, c.ebx);  // 006AAACA mov [esp+0x4C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 006AAACE mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 006AAAD2 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 006AAAD6 mov [esp+0x28], ebx
    W32(c.esp + 0x14u, c.ebx);  // 006AAADA mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 006AAADE mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 006AAAE2 mov [esp+0x1C], ebx
    Push(c, 0x81783Cu);  // 006AAAE6 push 0x81783C
    c.ecx = c.esp + 0x14u;  // 006AAAEB lea ecx, [esp+0x14]
    W8(c.esp + 0x50u, uint8_t(0x2u));  // 006AAAEF mov byte ptr [esp+0x50], 0x02
    CallAt(c, 0x0011EB50, 0x006AAAF9);  // 006AAAF4 call 0x0011EB50
    Push(c, c.ebx);  // 006AAAF9 push ebx
    c.ecx = c.esp + 0x24u;  // 006AAAFA lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 006AAAFE push ecx
    c.eax = 0xA106E9BDu;  // 006AAAFF mov eax, 0xA106E9BD
    Push(c, c.eax);  // 006AAB04 push eax
    c.edx = c.esp + 0x1Cu;  // 006AAB05 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006AAB09 push edx
    W8(c.esp + 0x5Cu, uint8_t(0x3u));  // 006AAB0A mov byte ptr [esp+0x5C], 0x03
    CallAt(c, 0x0011F5D0, 0x006AAB14);  // 006AAB0F call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006AAB14 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006AAB17 lea ecx, [esp+0x10]
    W8(c.esp + 0x4Cu, uint8_t(0x2u));  // 006AAB1B mov byte ptr [esp+0x4C], 0x02
    CallAt(c, 0x0011D640, 0x006AAB25);  // 006AAB20 call 0x0011D640
    c.eax = R32(c.esp + 0x28u);  // 006AAB25 mov eax, [esp+0x28]
    c.ecx = 0u;  // 006AAB29 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 006AAB2D setnle cl
    if (c.ecx == c.ebx) goto loc_006AAC27;  // 006AAB32 jz 0x006AAC27
    c.edi = 0u;  // 006AAB38 xor edi, edi
    c.esi = 0x1u;  // 006AAB3A mov esi, 0x01
loc_006AAB40:
    c.ebp = c.esi - 0x1u;  // 006AAB40 lea ebp, [esi-0x01]
    if (c.ebp < c.eax) {  // 006AAB45 jnb 0x006AAB4F
        c.eax = R32(c.esp + 0x20u);  // 006AAB47 mov eax, [esp+0x20]
        c.eax = c.eax + c.edi;  // 006AAB4B add eax, edi
        goto loc_006AAB64;  // 006AAB4D jmp 0x006AAB64
    }
    c.ecx = c.esi + 0x3u;  // 006AAB4F lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006AAB52 push ecx
    Push(c, c.esi);  // 006AAB53 push esi
    c.ecx = c.esp + 0x28u;  // 006AAB54 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x006AAB5D);  // 006AAB58 call 0x00015A90
    c.edx = R32(c.esp + 0x20u);  // 006AAB5D mov edx, [esp+0x20]
    c.eax = c.edi + c.edx * 1;  // 006AAB61 lea eax, [edi+edx*1]
loc_006AAB64:
    c.eax = R32(c.eax);  // 006AAB64 mov eax, [eax]
    Push(c, c.eax);  // 006AAB66 push eax
    CallAt(c, R32(0x922210u), 0x006AAB6D);  // 006AAB67 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006AAB6D add esp, 0x04
    if (c.eax == 0) goto loc_006AAC0B;  // 006AAB72 jz 0x006AAC0B
    LoadSS(c, 0, R32(0x922EB8u));  // 006AAB78 movss xmm0, dword ptr [0x00922EB8]
    ua = c.ebp; ub = R32(c.esp + 0x28u);
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 006AAB84 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006AAB8A movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 006AAB90 movss [esp+0x40], xmm0
    if (ua < ub) {  // 006AAB96 jnb 0x006AABA0
        c.eax = R32(c.esp + 0x20u);  // 006AAB98 mov eax, [esp+0x20]
        c.eax = c.eax + c.edi;  // 006AAB9C add eax, edi
        goto loc_006AABB5;  // 006AAB9E jmp 0x006AABB5
    }
    c.ecx = c.esi + 0x3u;  // 006AABA0 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006AABA3 push ecx
    Push(c, c.esi);  // 006AABA4 push esi
    c.ecx = c.esp + 0x28u;  // 006AABA5 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x006AABAE);  // 006AABA9 call 0x00015A90
    c.edx = R32(c.esp + 0x20u);  // 006AABAE mov edx, [esp+0x20]
    c.eax = c.edi + c.edx * 1;  // 006AABB2 lea eax, [edi+edx*1]
loc_006AABB5:
    c.eax = R32(c.eax);  // 006AABB5 mov eax, [eax]
    Push(c, c.eax);  // 006AABB7 push eax
    CallAt(c, R32(0x922B90u), 0x006AABBE);  // 006AABB8 call [0x00922B90]
    c.eax = c.eax + 0x64u;  // 006AABBE add eax, 0x64
    W32(c.esp + 0x14u, c.eax);  // 006AABC1 mov [esp+0x14], eax
    c.eax = R32(c.esp + 0x2Cu);  // 006AABC5 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x4u;  // 006AABC9 add esp, 0x04
    if (c.ebp < c.eax) {  // 006AABCE jnb 0x006AABD9
        c.ecx = R32(c.esp + 0x20u);  // 006AABD0 mov ecx, [esp+0x20]
        c.eax = c.edi + c.ecx * 1;  // 006AABD4 lea eax, [edi+ecx*1]
        goto loc_006AABED;  // 006AABD7 jmp 0x006AABED
    }
    c.edx = c.esi + 0x3u;  // 006AABD9 lea edx, [esi+0x03]
    Push(c, c.edx);  // 006AABDC push edx
    Push(c, c.esi);  // 006AABDD push esi
    c.ecx = c.esp + 0x28u;  // 006AABDE lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x006AABE7);  // 006AABE2 call 0x00015A90
    c.eax = R32(c.esp + 0x20u);  // 006AABE7 mov eax, [esp+0x20]
    c.eax = c.eax + c.edi;  // 006AABEB add eax, edi
loc_006AABED:
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 006AABED fild [esp+0x10]
    c.eax = R32(c.eax);  // 006AABF1 mov eax, [eax]
    c.ecx = c.esp + 0x38u;  // 006AABF3 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 006AABF7 push ecx
    FstpF(c, c.esp + 0x14u);  // 006AABF8 fstp [esp+0x14]
    c.edx = R32(c.esp + 0x14u);  // 006AABFC mov edx, [esp+0x14]
    Push(c, c.edx);  // 006AAC00 push edx
    Push(c, c.eax);  // 006AAC01 push eax
    CallAt(c, R32(0x922558u), 0x006AAC08);  // 006AAC02 call [0x00922558]
    c.esp = c.esp + 0xCu;  // 006AAC08 add esp, 0x0C
loc_006AAC0B:
    c.eax = R32(c.esp + 0x28u);  // 006AAC0B mov eax, [esp+0x28]
    c.esi = c.esi + 1u;  // 006AAC0F inc esi
    c.edx = 0u;  // 006AAC10 xor edx, edx
    c.ecx = c.esi - 0x1u;  // 006AAC12 lea ecx, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 006AAC15 add edi, 0x04
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 006AAC1A setl dl
    c.ecx = c.edx;  // 006AAC1D mov ecx, edx
    if (c.ecx != c.ebx) goto loc_006AAB40;  // 006AAC21 jnz 0x006AAB40
loc_006AAC27:
    Push(c, 0x817820u);  // 006AAC27 push 0x817820
    c.ecx = c.esp + 0x14u;  // 006AAC2C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006AAC35);  // 006AAC30 call 0x0011EB50
    Push(c, c.ebx);  // 006AAC35 push ebx
    c.ecx = c.esp + 0x30u;  // 006AAC36 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 006AAC3A push ecx
    c.eax = 0xA106E9BDu;  // 006AAC3B mov eax, 0xA106E9BD
    Push(c, c.eax);  // 006AAC40 push eax
    c.edx = c.esp + 0x1Cu;  // 006AAC41 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006AAC45 push edx
    W8(c.esp + 0x5Cu, uint8_t(0x4u));  // 006AAC46 mov byte ptr [esp+0x5C], 0x04
    CallAt(c, 0x0011F5D0, 0x006AAC50);  // 006AAC4B call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006AAC50 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006AAC53 lea ecx, [esp+0x10]
    W8(c.esp + 0x4Cu, uint8_t(0x2u));  // 006AAC57 mov byte ptr [esp+0x4C], 0x02
    CallAt(c, 0x0011D640, 0x006AAC61);  // 006AAC5C call 0x0011D640
    c.ecx = R32(c.esp + 0x34u);  // 006AAC61 mov ecx, [esp+0x34]
    c.eax = 0u;  // 006AAC65 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 006AAC69 setnle al
    if (c.eax == c.ebx) goto loc_006AAD67;  // 006AAC6E jz 0x006AAD67
    c.edi = 0u;  // 006AAC74 xor edi, edi
    c.esi = 0x1u;  // 006AAC76 mov esi, 0x01
    goto loc_006AAC80;  // 006AAC7B jmp 0x006AAC80
loc_006AAC80:
    c.ebp = c.esi - 0x1u;  // 006AAC80 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 006AAC85 jnb 0x006AAC8F
        c.eax = R32(c.esp + 0x2Cu);  // 006AAC87 mov eax, [esp+0x2C]
        c.eax = c.eax + c.edi;  // 006AAC8B add eax, edi
        goto loc_006AACA4;  // 006AAC8D jmp 0x006AACA4
    }
    c.ecx = c.esi + 0x3u;  // 006AAC8F lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006AAC92 push ecx
    Push(c, c.esi);  // 006AAC93 push esi
    c.ecx = c.esp + 0x34u;  // 006AAC94 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x006AAC9D);  // 006AAC98 call 0x00015A90
    c.edx = R32(c.esp + 0x2Cu);  // 006AAC9D mov edx, [esp+0x2C]
    c.eax = c.edi + c.edx * 1;  // 006AACA1 lea eax, [edi+edx*1]
loc_006AACA4:
    c.eax = R32(c.eax);  // 006AACA4 mov eax, [eax]
    Push(c, c.eax);  // 006AACA6 push eax
    CallAt(c, R32(0x922210u), 0x006AACAD);  // 006AACA7 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006AACAD add esp, 0x04
    if (c.eax == 0) goto loc_006AAD4B;  // 006AACB2 jz 0x006AAD4B
    LoadSS(c, 0, R32(0x922EB8u));  // 006AACB8 movss xmm0, dword ptr [0x00922EB8]
    ua = c.ebp; ub = R32(c.esp + 0x34u);
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 006AACC4 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006AACCA movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 006AACD0 movss [esp+0x40], xmm0
    if (ua < ub) {  // 006AACD6 jnb 0x006AACE0
        c.eax = R32(c.esp + 0x2Cu);  // 006AACD8 mov eax, [esp+0x2C]
        c.eax = c.eax + c.edi;  // 006AACDC add eax, edi
        goto loc_006AACF5;  // 006AACDE jmp 0x006AACF5
    }
    c.ecx = c.esi + 0x3u;  // 006AACE0 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006AACE3 push ecx
    Push(c, c.esi);  // 006AACE4 push esi
    c.ecx = c.esp + 0x34u;  // 006AACE5 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x006AACEE);  // 006AACE9 call 0x00015A90
    c.edx = R32(c.esp + 0x2Cu);  // 006AACEE mov edx, [esp+0x2C]
    c.eax = c.edi + c.edx * 1;  // 006AACF2 lea eax, [edi+edx*1]
loc_006AACF5:
    c.eax = R32(c.eax);  // 006AACF5 mov eax, [eax]
    Push(c, c.eax);  // 006AACF7 push eax
    CallAt(c, R32(0x922B90u), 0x006AACFE);  // 006AACF8 call [0x00922B90]
    c.eax = c.eax + 0x64u;  // 006AACFE add eax, 0x64
    W32(c.esp + 0x14u, c.eax);  // 006AAD01 mov [esp+0x14], eax
    c.eax = R32(c.esp + 0x38u);  // 006AAD05 mov eax, [esp+0x38]
    c.esp = c.esp + 0x4u;  // 006AAD09 add esp, 0x04
    if (c.ebp < c.eax) {  // 006AAD0E jnb 0x006AAD19
        c.ecx = R32(c.esp + 0x2Cu);  // 006AAD10 mov ecx, [esp+0x2C]
        c.eax = c.edi + c.ecx * 1;  // 006AAD14 lea eax, [edi+ecx*1]
        goto loc_006AAD2D;  // 006AAD17 jmp 0x006AAD2D
    }
    c.edx = c.esi + 0x3u;  // 006AAD19 lea edx, [esi+0x03]
    Push(c, c.edx);  // 006AAD1C push edx
    Push(c, c.esi);  // 006AAD1D push esi
    c.ecx = c.esp + 0x34u;  // 006AAD1E lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x006AAD27);  // 006AAD22 call 0x00015A90
    c.eax = R32(c.esp + 0x2Cu);  // 006AAD27 mov eax, [esp+0x2C]
    c.eax = c.eax + c.edi;  // 006AAD2B add eax, edi
loc_006AAD2D:
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 006AAD2D fild [esp+0x10]
    c.eax = R32(c.eax);  // 006AAD31 mov eax, [eax]
    c.ecx = c.esp + 0x38u;  // 006AAD33 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 006AAD37 push ecx
    FstpF(c, c.esp + 0x14u);  // 006AAD38 fstp [esp+0x14]
    c.edx = R32(c.esp + 0x14u);  // 006AAD3C mov edx, [esp+0x14]
    Push(c, c.edx);  // 006AAD40 push edx
    Push(c, c.eax);  // 006AAD41 push eax
    CallAt(c, R32(0x922558u), 0x006AAD48);  // 006AAD42 call [0x00922558]
    c.esp = c.esp + 0xCu;  // 006AAD48 add esp, 0x0C
loc_006AAD4B:
    c.ecx = R32(c.esp + 0x34u);  // 006AAD4B mov ecx, [esp+0x34]
    c.esi = c.esi + 1u;  // 006AAD4F inc esi
    c.edx = 0u;  // 006AAD50 xor edx, edx
    c.eax = c.esi - 0x1u;  // 006AAD52 lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 006AAD55 add edi, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 006AAD5A setl dl
    c.eax = c.edx;  // 006AAD5D mov eax, edx
    if (c.eax != c.ebx) goto loc_006AAC80;  // 006AAD61 jnz 0x006AAC80
loc_006AAD67:
    Push(c, 0x8177FCu);  // 006AAD67 push 0x8177FC
    c.ecx = c.esp + 0x14u;  // 006AAD6C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006AAD75);  // 006AAD70 call 0x0011EB50
    Push(c, c.ebx);  // 006AAD75 push ebx
    c.ecx = c.esp + 0x18u;  // 006AAD76 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006AAD7A push ecx
    c.eax = 0xA106E9BDu;  // 006AAD7B mov eax, 0xA106E9BD
    Push(c, c.eax);  // 006AAD80 push eax
    c.edx = c.esp + 0x1Cu;  // 006AAD81 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006AAD85 push edx
    W8(c.esp + 0x5Cu, uint8_t(0x5u));  // 006AAD86 mov byte ptr [esp+0x5C], 0x05
    CallAt(c, 0x0011F5D0, 0x006AAD90);  // 006AAD8B call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006AAD90 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006AAD93 lea ecx, [esp+0x10]
    W8(c.esp + 0x4Cu, uint8_t(0x2u));  // 006AAD97 mov byte ptr [esp+0x4C], 0x02
    CallAt(c, 0x0011D640, 0x006AADA1);  // 006AAD9C call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 006AADA1 mov ecx, [esp+0x1C]
    c.eax = 0u;  // 006AADA5 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 006AADA9 setnle al
    if (c.eax == c.ebx) goto loc_006AAEA7;  // 006AADAE jz 0x006AAEA7
    c.edi = 0u;  // 006AADB4 xor edi, edi
    c.esi = 0x1u;  // 006AADB6 mov esi, 0x01
    goto loc_006AADC0;  // 006AADBB jmp 0x006AADC0
loc_006AADC0:
    c.ebp = c.esi - 0x1u;  // 006AADC0 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 006AADC5 jnb 0x006AADCF
        c.eax = R32(c.esp + 0x14u);  // 006AADC7 mov eax, [esp+0x14]
        c.eax = c.eax + c.edi;  // 006AADCB add eax, edi
        goto loc_006AADE4;  // 006AADCD jmp 0x006AADE4
    }
    c.ecx = c.esi + 0x3u;  // 006AADCF lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006AADD2 push ecx
    Push(c, c.esi);  // 006AADD3 push esi
    c.ecx = c.esp + 0x1Cu;  // 006AADD4 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x006AADDD);  // 006AADD8 call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 006AADDD mov edx, [esp+0x14]
    c.eax = c.edi + c.edx * 1;  // 006AADE1 lea eax, [edi+edx*1]
loc_006AADE4:
    c.eax = R32(c.eax);  // 006AADE4 mov eax, [eax]
    Push(c, c.eax);  // 006AADE6 push eax
    CallAt(c, R32(0x922210u), 0x006AADED);  // 006AADE7 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006AADED add esp, 0x04
    if (c.eax == 0) goto loc_006AAE8B;  // 006AADF2 jz 0x006AAE8B
    LoadSS(c, 0, R32(0x922EB8u));  // 006AADF8 movss xmm0, dword ptr [0x00922EB8]
    ua = c.ebp; ub = R32(c.esp + 0x1Cu);
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 006AAE04 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006AAE0A movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 006AAE10 movss [esp+0x40], xmm0
    if (ua < ub) {  // 006AAE16 jnb 0x006AAE20
        c.eax = R32(c.esp + 0x14u);  // 006AAE18 mov eax, [esp+0x14]
        c.eax = c.eax + c.edi;  // 006AAE1C add eax, edi
        goto loc_006AAE35;  // 006AAE1E jmp 0x006AAE35
    }
    c.ecx = c.esi + 0x3u;  // 006AAE20 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006AAE23 push ecx
    Push(c, c.esi);  // 006AAE24 push esi
    c.ecx = c.esp + 0x1Cu;  // 006AAE25 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x006AAE2E);  // 006AAE29 call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 006AAE2E mov edx, [esp+0x14]
    c.eax = c.edi + c.edx * 1;  // 006AAE32 lea eax, [edi+edx*1]
loc_006AAE35:
    c.eax = R32(c.eax);  // 006AAE35 mov eax, [eax]
    Push(c, c.eax);  // 006AAE37 push eax
    CallAt(c, R32(0x922B90u), 0x006AAE3E);  // 006AAE38 call [0x00922B90]
    c.eax = c.eax + 0x64u;  // 006AAE3E add eax, 0x64
    W32(c.esp + 0x14u, c.eax);  // 006AAE41 mov [esp+0x14], eax
    c.eax = R32(c.esp + 0x20u);  // 006AAE45 mov eax, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 006AAE49 add esp, 0x04
    if (c.ebp < c.eax) {  // 006AAE4E jnb 0x006AAE59
        c.ecx = R32(c.esp + 0x14u);  // 006AAE50 mov ecx, [esp+0x14]
        c.eax = c.edi + c.ecx * 1;  // 006AAE54 lea eax, [edi+ecx*1]
        goto loc_006AAE6D;  // 006AAE57 jmp 0x006AAE6D
    }
    c.edx = c.esi + 0x3u;  // 006AAE59 lea edx, [esi+0x03]
    Push(c, c.edx);  // 006AAE5C push edx
    Push(c, c.esi);  // 006AAE5D push esi
    c.ecx = c.esp + 0x1Cu;  // 006AAE5E lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x006AAE67);  // 006AAE62 call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 006AAE67 mov eax, [esp+0x14]
    c.eax = c.eax + c.edi;  // 006AAE6B add eax, edi
loc_006AAE6D:
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 006AAE6D fild [esp+0x10]
    c.eax = R32(c.eax);  // 006AAE71 mov eax, [eax]
    c.ecx = c.esp + 0x38u;  // 006AAE73 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 006AAE77 push ecx
    FstpF(c, c.esp + 0x14u);  // 006AAE78 fstp [esp+0x14]
    c.edx = R32(c.esp + 0x14u);  // 006AAE7C mov edx, [esp+0x14]
    Push(c, c.edx);  // 006AAE80 push edx
    Push(c, c.eax);  // 006AAE81 push eax
    CallAt(c, R32(0x922558u), 0x006AAE88);  // 006AAE82 call [0x00922558]
    c.esp = c.esp + 0xCu;  // 006AAE88 add esp, 0x0C
loc_006AAE8B:
    c.ecx = R32(c.esp + 0x1Cu);  // 006AAE8B mov ecx, [esp+0x1C]
    c.esi = c.esi + 1u;  // 006AAE8F inc esi
    c.edx = 0u;  // 006AAE90 xor edx, edx
    c.eax = c.esi - 0x1u;  // 006AAE92 lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 006AAE95 add edi, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 006AAE9A setl dl
    c.eax = c.edx;  // 006AAE9D mov eax, edx
    if (c.eax != c.ebx) goto loc_006AADC0;  // 006AAEA1 jnz 0x006AADC0
loc_006AAEA7:
    c.eax = R32(c.esp + 0x14u);  // 006AAEA7 mov eax, [esp+0x14]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 006AAEAD mov byte ptr [esp+0x4C], 0x01
    if (ua != ub) {  // 006AAEB2 jz 0x006AAEBD
        Push(c, c.eax);  // 006AAEB4 push eax
        CallAt(c, 0x002F5E10, 0x006AAEBA);  // 006AAEB5 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006AAEBA add esp, 0x04
    }
    c.eax = R32(c.esp + 0x20u);  // 006AAEBD mov eax, [esp+0x20]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 006AAEC3 mov byte ptr [esp+0x4C], bl
    if (ua != ub) {  // 006AAEC7 jz 0x006AAED2
        Push(c, c.eax);  // 006AAEC9 push eax
        CallAt(c, 0x002F5E10, 0x006AAECF);  // 006AAECA call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006AAECF add esp, 0x04
    }
    c.eax = R32(c.esp + 0x2Cu);  // 006AAED2 mov eax, [esp+0x2C]
    c.edi = Pop(c);  // 006AAED6 pop edi
    c.esi = Pop(c);  // 006AAED7 pop esi
    c.ebp = Pop(c);  // 006AAED8 pop ebp
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 006AAEDB mov dword ptr [esp+0x40], 0xFFFFFFFF
    c.ebx = Pop(c);  // 006AAEE3 pop ebx
    if (ua != ub) {  // 006AAEE4 jz 0x006AAEEF
        Push(c, c.eax);  // 006AAEE6 push eax
        CallAt(c, 0x002F5E10, 0x006AAEEC);  // 006AAEE7 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006AAEEC add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x34u);  // 006AAEEF mov ecx, [esp+0x34]
    W32(c.fs_base, c.ecx);  // 006AAEF3 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x40u;  // 006AAEFA add esp, 0x40
    return Ret(c);  // 006AAEFD ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(006A9AE0) { decomp::BroLvl_omaheach_AddObjectivesWithPositions(ctx); }
DECOMP_FUNC(006AAAA0) { decomp::BroLvl_omaha_beach_SetupWehrmachtActors(ctx); }
