// ui / fe_options, agent 2 round 57: large functions of docs/decomp/LARGE.md, instruction by instruction, drafted by
// tools/decomp/draft.py (each line keeps the instruction it comes from): the same registers, pushes and return addresses as
// the game. How each was checked is in its row of the batch table.
#include <cmath>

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

// FE_SetupGameplayOptions (00328720): the gameplay options page: subtitles, crosshair, friendly tags, tank style, ADS toggle and reset entries with their labels, value texts, arrows and help bar found in the panel and set
void FE_SetupGameplayOptions(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 00328720 push ecx
    Push(c, c.ebx);  // 00328721 push ebx
    Push(c, c.edi);  // 00328722 push edi
    c.edi = c.eax;  // 00328723 mov edi, eax
    Push(c, 0x2u);  // 00328725 push 0x02
    W32(c.esi + 0x34u, c.edi);  // 00328727 mov [esi+0x34], edi
    CallAt(c, 0x00310070, 0x0032872F);  // 0032872A call 0x00310070
    c.eax = R32(c.esi + 0x34u);  // 0032872F mov eax, [esi+0x34]
    c.edi = R32(c.esi);  // 00328732 mov edi, [esi]
    Push(c, 0x0u);  // 00328734 push 0x00
    Push(c, c.eax);  // 00328736 push eax
    c.ebx = 0x82C308u;  // 00328737 mov ebx, 0x82C308
    CallAt(c, 0x003215C0, 0x00328741);  // 0032873C call 0x003215C0
    Push(c, c.eax);  // 00328741 push eax
    Push(c, 0x0u);  // 00328742 push 0x00
    c.ecx = c.esi;  // 00328744 mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x00328749);  // 00328746 call [edi+0x04]
    c.ecx = R32(c.esi + 0x34u);  // 00328749 mov ecx, [esi+0x34]
    c.edi = R32(c.esi);  // 0032874C mov edi, [esi]
    Push(c, 0x0u);  // 0032874E push 0x00
    Push(c, c.ecx);  // 00328750 push ecx
    c.ebx = 0x82C820u;  // 00328751 mov ebx, 0x82C820
    CallAt(c, 0x003215C0, 0x0032875B);  // 00328756 call 0x003215C0
    Push(c, c.eax);  // 0032875B push eax
    Push(c, 0x1u);  // 0032875C push 0x01
    c.ecx = c.esi;  // 0032875E mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x00328763);  // 00328760 call [edi+0x04]
    c.edx = R32(c.esi + 0x34u);  // 00328763 mov edx, [esi+0x34]
    c.edi = R32(c.esi);  // 00328766 mov edi, [esi]
    Push(c, 0x0u);  // 00328768 push 0x00
    Push(c, c.edx);  // 0032876A push edx
    c.ebx = 0x82C2F8u;  // 0032876B mov ebx, 0x82C2F8
    CallAt(c, 0x003215C0, 0x00328775);  // 00328770 call 0x003215C0
    Push(c, c.eax);  // 00328775 push eax
    Push(c, 0x2u);  // 00328776 push 0x02
    c.ecx = c.esi;  // 00328778 mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x0032877D);  // 0032877A call [edi+0x04]
    c.eax = R32(c.esi + 0x34u);  // 0032877D mov eax, [esi+0x34]
    c.edi = R32(c.esi);  // 00328780 mov edi, [esi]
    Push(c, 0x0u);  // 00328782 push 0x00
    Push(c, c.eax);  // 00328784 push eax
    c.ebx = 0x82C2ECu;  // 00328785 mov ebx, 0x82C2EC
    CallAt(c, 0x003215C0, 0x0032878F);  // 0032878A call 0x003215C0
    Push(c, c.eax);  // 0032878F push eax
    Push(c, 0x3u);  // 00328790 push 0x03
    c.ecx = c.esi;  // 00328792 mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x00328797);  // 00328794 call [edi+0x04]
    c.ecx = R32(c.esi + 0x34u);  // 00328797 mov ecx, [esi+0x34]
    c.edi = R32(c.esi);  // 0032879A mov edi, [esi]
    Push(c, 0x0u);  // 0032879C push 0x00
    Push(c, c.ecx);  // 0032879E push ecx
    c.ebx = 0x82C7E0u;  // 0032879F mov ebx, 0x82C7E0
    CallAt(c, 0x003215C0, 0x003287A9);  // 003287A4 call 0x003215C0
    Push(c, c.eax);  // 003287A9 push eax
    Push(c, 0x4u);  // 003287AA push 0x04
    c.ecx = c.esi;  // 003287AC mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x003287B1);  // 003287AE call [edi+0x04]
    c.edx = R32(c.esi + 0x34u);  // 003287B1 mov edx, [esi+0x34]
    c.edi = R32(c.esi);  // 003287B4 mov edi, [esi]
    Push(c, 0x0u);  // 003287B6 push 0x00
    Push(c, c.edx);  // 003287B8 push edx
    c.ebx = 0x82C2DCu;  // 003287B9 mov ebx, 0x82C2DC
    CallAt(c, 0x003215C0, 0x003287C3);  // 003287BE call 0x003215C0
    Push(c, c.eax);  // 003287C3 push eax
    Push(c, 0x5u);  // 003287C4 push 0x05
    c.ecx = c.esi;  // 003287C6 mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x003287CB);  // 003287C8 call [edi+0x04]
    c.eax = R32(c.esi + 0x34u);  // 003287CB mov eax, [esi+0x34]
    c.edi = R32(c.esi);  // 003287CE mov edi, [esi]
    Push(c, 0x0u);  // 003287D0 push 0x00
    Push(c, c.eax);  // 003287D2 push eax
    c.ebx = 0x82C2D0u;  // 003287D3 mov ebx, 0x82C2D0
    CallAt(c, 0x003215C0, 0x003287DD);  // 003287D8 call 0x003215C0
    Push(c, c.eax);  // 003287DD push eax
    Push(c, 0x6u);  // 003287DE push 0x06
    c.ecx = c.esi;  // 003287E0 mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x003287E5);  // 003287E2 call [edi+0x04]
    c.ecx = R32(c.esi + 0x4u);  // 003287E5 mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx);  // 003287E8 mov ecx, [ecx]
    c.edx = R32(c.ecx);  // 003287EA mov edx, [ecx]
    Push(c, 0x82C708u);  // 003287EC push 0x82C708
    CallAt(c, R32(c.edx + 0x30u), 0x003287F4);  // 003287F1 call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 003287F4 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x4u);  // 003287F7 mov ecx, [eax+0x04]
    c.edx = R32(c.ecx);  // 003287FA mov edx, [ecx]
    Push(c, 0x82C750u);  // 003287FC push 0x82C750
    CallAt(c, R32(c.edx + 0x30u), 0x00328804);  // 00328801 call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 00328804 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x8u);  // 00328807 mov ecx, [eax+0x08]
    c.edx = R32(c.ecx);  // 0032880A mov edx, [ecx]
    Push(c, 0x82C734u);  // 0032880C push 0x82C734
    CallAt(c, R32(c.edx + 0x30u), 0x00328814);  // 00328811 call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 00328814 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0xCu);  // 00328817 mov ecx, [eax+0x0C]
    c.edx = R32(c.ecx);  // 0032881A mov edx, [ecx]
    Push(c, 0x82C6F0u);  // 0032881C push 0x82C6F0
    CallAt(c, R32(c.edx + 0x30u), 0x00328824);  // 00328821 call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 00328824 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x10u);  // 00328827 mov ecx, [eax+0x10]
    c.edx = R32(c.ecx);  // 0032882A mov edx, [ecx]
    Push(c, 0x82C6D8u);  // 0032882C push 0x82C6D8
    CallAt(c, R32(c.edx + 0x30u), 0x00328834);  // 00328831 call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 00328834 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x14u);  // 00328837 mov ecx, [eax+0x14]
    c.edx = R32(c.ecx);  // 0032883A mov edx, [ecx]
    Push(c, 0x82C2B0u);  // 0032883C push 0x82C2B0
    CallAt(c, R32(c.edx + 0x30u), 0x00328844);  // 00328841 call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 00328844 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x18u);  // 00328847 mov ecx, [eax+0x18]
    c.edx = R32(c.ecx);  // 0032884A mov edx, [ecx]
    Push(c, 0x82C294u);  // 0032884C push 0x82C294
    CallAt(c, R32(c.edx + 0x30u), 0x00328854);  // 00328851 call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 00328854 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0xCu);  // 00328857 mov ecx, [eax+0x0C]
    c.edx = R32(c.ecx);  // 0032885A mov edx, [ecx]
    Push(c, 0x3F333333u);  // 0032885C push 0x3F333333
    CallAt(c, R32(c.edx + 0x5Cu), 0x00328864);  // 00328861 call [edx+0x5C]
    c.eax = R32(c.esi + 0x4u);  // 00328864 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x10u);  // 00328867 mov ecx, [eax+0x10]
    c.edx = R32(c.ecx);  // 0032886A mov edx, [ecx]
    Push(c, 0x3F333333u);  // 0032886C push 0x3F333333
    CallAt(c, R32(c.edx + 0x5Cu), 0x00328874);  // 00328871 call [edx+0x5C]
    c.eax = R32(c.esi + 0x34u);  // 00328874 mov eax, [esi+0x34]
    Push(c, c.eax);  // 00328877 push eax
    c.ebx = 0x82C284u;  // 00328878 mov ebx, 0x82C284
    CallAt(c, 0x003215C0, 0x00328882);  // 0032887D call 0x003215C0
    c.edx = R32(c.eax);  // 00328882 mov edx, [eax]
    Push(c, 0x82C348u);  // 00328884 push 0x82C348
    c.ecx = c.eax;  // 00328889 mov ecx, eax
    CallAt(c, R32(c.edx + 0x6Cu), 0x0032888E);  // 0032888B call [edx+0x6C]
    c.eax = R32(c.esi + 0x34u);  // 0032888E mov eax, [esi+0x34]
    Push(c, c.eax);  // 00328891 push eax
    CallAt(c, 0x003215C0, 0x00328897);  // 00328892 call 0x003215C0
    c.edx = R32(c.eax);  // 00328897 mov edx, [eax]
    W8(c.esp + 0x8u, uint8_t(0x19u));  // 00328899 mov byte ptr [esp+0x08], 0x19
    W8(c.esp + 0x9u, uint8_t(0x21u));  // 0032889E mov byte ptr [esp+0x09], 0x21
    W8(c.esp + 0xAu, uint8_t(0x28u));  // 003288A3 mov byte ptr [esp+0x0A], 0x28
    W8(c.esp + 0xBu, uint8_t(0xFFu));  // 003288A8 mov byte ptr [esp+0x0B], 0xFF
    c.ecx = R32(c.esp + 0x8u);  // 003288AD mov ecx, [esp+0x08]
    Push(c, c.ecx);  // 003288B1 push ecx
    c.ecx = c.eax;  // 003288B2 mov ecx, eax
    CallAt(c, R32(c.edx + 0x90u), 0x003288BA);  // 003288B4 call [edx+0x90]
    c.edx = R32(c.esi + 0x34u);  // 003288BA mov edx, [esi+0x34]
    Push(c, c.edx);  // 003288BD push edx
    c.ebx = 0x82C68Cu;  // 003288BE mov ebx, 0x82C68C
    CallAt(c, 0x003215C0, 0x003288C8);  // 003288C3 call 0x003215C0
    W32(c.esi + 0x3Cu, c.eax);  // 003288C8 mov [esi+0x3C], eax
    c.eax = R32(c.esi + 0x34u);  // 003288CB mov eax, [esi+0x34]
    Push(c, c.eax);  // 003288CE push eax
    c.ebx = 0x82C274u;  // 003288CF mov ebx, 0x82C274
    CallAt(c, 0x003215C0, 0x003288D9);  // 003288D4 call 0x003215C0
    c.ecx = R32(c.esi + 0x34u);  // 003288D9 mov ecx, [esi+0x34]
    Push(c, c.ecx);  // 003288DC push ecx
    c.ebx = 0x82C260u;  // 003288DD mov ebx, 0x82C260
    W32(c.esi + 0x40u, c.eax);  // 003288E2 mov [esi+0x40], eax
    CallAt(c, 0x003215C0, 0x003288EA);  // 003288E5 call 0x003215C0
    c.edx = R32(c.esi + 0x34u);  // 003288EA mov edx, [esi+0x34]
    Push(c, c.edx);  // 003288ED push edx
    c.ebx = 0x82C250u;  // 003288EE mov ebx, 0x82C250
    W32(c.esi + 0x44u, c.eax);  // 003288F3 mov [esi+0x44], eax
    CallAt(c, 0x003215C0, 0x003288FB);  // 003288F6 call 0x003215C0
    W32(c.esi + 0x48u, c.eax);  // 003288FB mov [esi+0x48], eax
    c.eax = R32(c.esi + 0x34u);  // 003288FE mov eax, [esi+0x34]
    Push(c, c.eax);  // 00328901 push eax
    c.ebx = 0x82C63Cu;  // 00328902 mov ebx, 0x82C63C
    CallAt(c, 0x003215C0, 0x0032890C);  // 00328907 call 0x003215C0
    W32(c.esi + 0x4Cu, c.eax);  // 0032890C mov [esi+0x4C], eax
    c.eax = R32(c.esi + 0x34u);  // 0032890F mov eax, [esi+0x34]
    Push(c, 0x82C244u);  // 00328912 push 0x82C244
    CallAt(c, 0x00321650, 0x0032891C);  // 00328917 call 0x00321650
    W32(c.esi + 0x50u, c.eax);  // 0032891C mov [esi+0x50], eax
    c.eax = R32(c.esi + 0x34u);  // 0032891F mov eax, [esi+0x34]
    Push(c, 0x82C234u);  // 00328922 push 0x82C234
    CallAt(c, 0x00321650, 0x0032892C);  // 00328927 call 0x00321650
    W32(c.esi + 0x54u, c.eax);  // 0032892C mov [esi+0x54], eax
    c.eax = R32(c.esi + 0x34u);  // 0032892F mov eax, [esi+0x34]
    Push(c, 0x82C228u);  // 00328932 push 0x82C228
    CallAt(c, 0x00321650, 0x0032893C);  // 00328937 call 0x00321650
    W32(c.esi + 0x58u, c.eax);  // 0032893C mov [esi+0x58], eax
    c.eax = R32(c.esi + 0x34u);  // 0032893F mov eax, [esi+0x34]
    Push(c, 0x82C218u);  // 00328942 push 0x82C218
    CallAt(c, 0x00321650, 0x0032894C);  // 00328947 call 0x00321650
    W32(c.esi + 0x5Cu, c.eax);  // 0032894C mov [esi+0x5C], eax
    c.eax = R32(c.esi + 0x34u);  // 0032894F mov eax, [esi+0x34]
    Push(c, 0x82C20Cu);  // 00328952 push 0x82C20C
    CallAt(c, 0x00321650, 0x0032895C);  // 00328957 call 0x00321650
    W32(c.esi + 0x60u, c.eax);  // 0032895C mov [esi+0x60], eax
    c.eax = R32(c.esi + 0x34u);  // 0032895F mov eax, [esi+0x34]
    Push(c, 0x82C1FCu);  // 00328962 push 0x82C1FC
    CallAt(c, 0x00321650, 0x0032896C);  // 00328967 call 0x00321650
    W32(c.esi + 0x64u, c.eax);  // 0032896C mov [esi+0x64], eax
    c.eax = R32(c.esi + 0x34u);  // 0032896F mov eax, [esi+0x34]
    Push(c, 0x82C1F0u);  // 00328972 push 0x82C1F0
    CallAt(c, 0x00321650, 0x0032897C);  // 00328977 call 0x00321650
    W32(c.esi + 0x68u, c.eax);  // 0032897C mov [esi+0x68], eax
    c.eax = R32(c.esi + 0x34u);  // 0032897F mov eax, [esi+0x34]
    Push(c, 0x82C1E0u);  // 00328982 push 0x82C1E0
    CallAt(c, 0x00321650, 0x0032898C);  // 00328987 call 0x00321650
    W32(c.esi + 0x6Cu, c.eax);  // 0032898C mov [esi+0x6C], eax
    c.eax = R32(c.esi + 0x34u);  // 0032898F mov eax, [esi+0x34]
    Push(c, 0x82C1D4u);  // 00328992 push 0x82C1D4
    CallAt(c, 0x00321650, 0x0032899C);  // 00328997 call 0x00321650
    W32(c.esi + 0x70u, c.eax);  // 0032899C mov [esi+0x70], eax
    c.eax = R32(c.esi + 0x34u);  // 0032899F mov eax, [esi+0x34]
    Push(c, 0x82C1C4u);  // 003289A2 push 0x82C1C4
    CallAt(c, 0x00321650, 0x003289AC);  // 003289A7 call 0x00321650
    c.ecx = R32(c.esi + 0x50u);  // 003289AC mov ecx, [esi+0x50]
    W32(c.esi + 0x74u, c.eax);  // 003289AF mov [esi+0x74], eax
    c.edx = R32(c.ecx);  // 003289B2 mov edx, [ecx]
    c.eax = c.esp + 0x8u;  // 003289B4 lea eax, [esp+0x08]
    Push(c, c.eax);  // 003289B8 push eax
    CallAt(c, R32(c.edx + 0xACu), 0x003289BF);  // 003289B9 call [edx+0xAC]
    c.ecx = R32(c.eax);  // 003289BF mov ecx, [eax]
    W32(c.esi + 0x78u, c.ecx);  // 003289C1 mov [esi+0x78], ecx
    c.edx = R32(c.esi + 0x34u);  // 003289C4 mov edx, [esi+0x34]
    Push(c, c.edx);  // 003289C7 push edx
    c.ebx = 0x82CBD0u;  // 003289C8 mov ebx, 0x82CBD0
    CallAt(c, 0x003215C0, 0x003289D2);  // 003289CD call 0x003215C0
    Push(c, 0x98u);  // 003289D2 push 0x98
    c.edi = c.eax;  // 003289D7 mov edi, eax
    CallAt(c, 0x00042C10, 0x003289DE);  // 003289D9 call 0x00042C10
    c.ebx = c.eax;  // 003289DE mov ebx, eax
    c.esp = c.esp + 0x4u;  // 003289E0 add esp, 0x04
    if (c.ebx != 0) {  // 003289E5 jz 0x00328A3E
        c.eax = R32(c.edi);  // 003289E7 mov eax, [edi]
        c.ecx = c.esp + 0x8u;  // 003289E9 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 003289ED push ecx
        c.ecx = c.edi;  // 003289EE mov ecx, edi
        CallAt(c, R32(c.eax + 0xB4u), 0x003289F6);  // 003289F0 call [eax+0xB4]
        c.edx = R32(c.eax);  // 003289F6 mov edx, [eax]
        c.eax = R32(c.edi);  // 003289F8 mov eax, [edi]
        Push(c, c.edx);  // 003289FA push edx
        c.ecx = c.edi;  // 003289FB mov ecx, edi
        CallAt(c, R32(c.eax + 0xA4u), 0x00328A03);  // 003289FD call [eax+0xA4]
        c.edx = R32(c.edi);  // 00328A03 mov edx, [edi]
        Push(c, c.ecx);  // 00328A05 push ecx
        FstpF(c, c.esp);  // 00328A06 fstp [esp]
        Push(c, 0x0u);  // 00328A09 push 0x00
        Push(c, 0x0u);  // 00328A0B push 0x00
        c.ecx = c.edi;  // 00328A0D mov ecx, edi
        CallAt(c, R32(c.edx + 0xCCu), 0x00328A15);  // 00328A0F call [edx+0xCC]
        c.eax = R32(c.edi);  // 00328A15 mov eax, [edi]
        Push(c, c.ecx);  // 00328A17 push ecx
        c.ecx = c.edi;  // 00328A18 mov ecx, edi
        FstpF(c, c.esp);  // 00328A1A fstp [esp]
        CallAt(c, R32(c.eax + 0xC8u), 0x00328A23);  // 00328A1D call [eax+0xC8]
        c.edx = R32(c.edi);  // 00328A23 mov edx, [edi]
        Push(c, c.ecx);  // 00328A25 push ecx
        c.ecx = c.edi;  // 00328A26 mov ecx, edi
        FstpF(c, c.esp);  // 00328A28 fstp [esp]
        CallAt(c, R32(c.edx + 0xB0u), 0x00328A31);  // 00328A2B call [edx+0xB0]
        Push(c, c.eax);  // 00328A31 push eax
        Push(c, c.ebx);  // 00328A32 push ebx
        c.ecx = 0u;  // 00328A33 xor ecx, ecx
        c.edx = 0u;  // 00328A35 xor edx, edx
        CallAt(c, 0x00320690, 0x00328A3C);  // 00328A37 call 0x00320690
        goto loc_00328A40;  // 00328A3C jmp 0x00328A40
    }
    c.eax = 0u;  // 00328A3E xor eax, eax
loc_00328A40:
    W32(c.esi + 0x38u, c.eax);  // 00328A40 mov [esi+0x38], eax
    c.edx = R32(c.eax);  // 00328A43 mov edx, [eax]
    Push(c, 0x1u);  // 00328A45 push 0x01
    c.ecx = c.eax;  // 00328A47 mov ecx, eax
    CallAt(c, R32(c.edx + 0x13Cu), 0x00328A4F);  // 00328A49 call [edx+0x13C]
    c.ecx = R32(c.esi + 0x38u);  // 00328A4F mov ecx, [esi+0x38]
    c.eax = R32(c.ecx);  // 00328A52 mov eax, [ecx]
    Push(c, 0x82C37Cu);  // 00328A54 push 0x82C37C
    CallAt(c, R32(c.eax + 0x6Cu), 0x00328A5C);  // 00328A59 call [eax+0x6C]
    c.eax = R32(c.esi + 0x34u);  // 00328A5C mov eax, [esi+0x34]
    Push(c, 0x82C31Cu);  // 00328A5F push 0x82C31C
    CallAt(c, 0x00321650, 0x00328A69);  // 00328A64 call 0x00321650
    c.edi = c.eax;  // 00328A69 mov edi, eax
    c.eax = R32(c.esi + 0x34u);  // 00328A6B mov eax, [esi+0x34]
    Push(c, 0x82C314u);  // 00328A6E push 0x82C314
    CallAt(c, 0x00321650, 0x00328A78);  // 00328A73 call 0x00321650
    ua = c.edi;
    c.ebx = c.eax;  // 00328A7A mov ebx, eax
    if (ua != 0) {  // 00328A7C jz 0x00328A87
        c.edx = R32(c.edi);  // 00328A7E mov edx, [edi]
        Push(c, 0x0u);  // 00328A80 push 0x00
        c.ecx = c.edi;  // 00328A82 mov ecx, edi
        CallAt(c, R32(c.edx + 0x7Cu), 0x00328A87);  // 00328A84 call [edx+0x7C]
    }
    if (c.ebx != 0) {  // 00328A89 jz 0x00328A94
        c.eax = R32(c.ebx);  // 00328A8B mov eax, [ebx]
        Push(c, 0x0u);  // 00328A8D push 0x00
        c.ecx = c.ebx;  // 00328A8F mov ecx, ebx
        CallAt(c, R32(c.eax + 0x7Cu), 0x00328A94);  // 00328A91 call [eax+0x7C]
    }
    c.eax = R32(0x95F5DCu);  // 00328A94 mov eax, [0x0095F5DC]
    ua = c.eax;
    c.edi = Pop(c);  // 00328A9B pop edi
    c.ebx = Pop(c);  // 00328A9C pop ebx
    if (ua != 0) {  // 00328A9D jz 0x00328AE8
        c.ecx = R32(c.esi + 0x4u);  // 00328A9F mov ecx, [esi+0x04]
        c.ecx = R32(c.ecx);  // 00328AA2 mov ecx, [ecx]
        c.edx = R32(c.ecx);  // 00328AA4 mov edx, [ecx]
        Push(c, 0x1u);  // 00328AA6 push 0x01
        CallAt(c, R32(c.edx + 0x20u), 0x00328AAB);  // 00328AA8 call [edx+0x20]
        c.ecx = R32(c.esi + 0x50u);  // 00328AAB mov ecx, [esi+0x50]
        c.eax = R32(c.ecx);  // 00328AAE mov eax, [ecx]
        Push(c, 0x0u);  // 00328AB0 push 0x00
        CallAt(c, R32(c.eax + 0x7Cu), 0x00328AB5);  // 00328AB2 call [eax+0x7C]
        c.ecx = R32(c.esi + 0x54u);  // 00328AB5 mov ecx, [esi+0x54]
        c.edx = R32(c.ecx);  // 00328AB8 mov edx, [ecx]
        Push(c, 0x0u);  // 00328ABA push 0x00
        CallAt(c, R32(c.edx + 0x7Cu), 0x00328ABF);  // 00328ABC call [edx+0x7C]
        c.eax = R32(c.esi + 0x4u);  // 00328ABF mov eax, [esi+0x04]
        c.ecx = R32(c.eax);  // 00328AC2 mov ecx, [eax]
        c.edx = R32(c.ecx);  // 00328AC4 mov edx, [ecx]
        Push(c, 0x82DFEBu);  // 00328AC6 push 0x82DFEB
        CallAt(c, R32(c.edx + 0x34u), 0x00328ACE);  // 00328ACB call [edx+0x34]
        c.ecx = R32(c.esi + 0x3Cu);  // 00328ACE mov ecx, [esi+0x3C]
        c.eax = R32(c.ecx);  // 00328AD1 mov eax, [ecx]
        Push(c, 0x82DFEBu);  // 00328AD3 push 0x82DFEB
        CallAt(c, R32(c.eax + 0x78u), 0x00328ADB);  // 00328AD8 call [eax+0x78]
        c.ecx = R32(c.esi + 0x3Cu);  // 00328ADB mov ecx, [esi+0x3C]
        c.edx = R32(c.ecx);  // 00328ADE mov edx, [ecx]
        Push(c, 0x0u);  // 00328AE0 push 0x00
        CallAt(c, R32(c.edx + 0x88u), 0x00328AE8);  // 00328AE2 call [edx+0x88]
    }
    c.ecx = Pop(c);  // 00328AE8 pop ecx
    return Ret(c);  // 00328AE9 ret
}

// FE_SetupPauseOptions (00329480): the pause menu's options page: twelve entries with labels, value texts, arrows, three progress bars and both help bars found in the panel and set
void FE_SetupPauseOptions(X86Context& c) {
    Push(c, c.ecx);  // 00329480 push ecx
    Push(c, c.ebx);  // 00329481 push ebx
    Push(c, c.edi);  // 00329482 push edi
    c.edi = c.eax;  // 00329483 mov edi, eax
    Push(c, 0x2u);  // 00329485 push 0x02
    W32(c.esi + 0x34u, c.edi);  // 00329487 mov [esi+0x34], edi
    CallAt(c, 0x00310070, 0x0032948F);  // 0032948A call 0x00310070
    c.eax = R32(c.esi + 0x34u);  // 0032948F mov eax, [esi+0x34]
    Push(c, c.eax);  // 00329492 push eax
    c.ebx = 0x82C864u;  // 00329493 mov ebx, 0x82C864
    CallAt(c, 0x003215C0, 0x0032949D);  // 00329498 call 0x003215C0
    c.edx = R32(c.eax);  // 0032949D mov edx, [eax]
    Push(c, 0x82C96Cu);  // 0032949F push 0x82C96C
    c.ecx = c.eax;  // 003294A4 mov ecx, eax
    CallAt(c, R32(c.edx + 0x6Cu), 0x003294A9);  // 003294A6 call [edx+0x6C]
    c.eax = R32(c.esi + 0x34u);  // 003294A9 mov eax, [esi+0x34]
    c.edi = R32(c.esi);  // 003294AC mov edi, [esi]
    Push(c, 0x0u);  // 003294AE push 0x00
    Push(c, c.eax);  // 003294B0 push eax
    c.ebx = 0x82C858u;  // 003294B1 mov ebx, 0x82C858
    CallAt(c, 0x003215C0, 0x003294BB);  // 003294B6 call 0x003215C0
    Push(c, c.eax);  // 003294BB push eax
    Push(c, 0x0u);  // 003294BC push 0x00
    c.ecx = c.esi;  // 003294BE mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x003294C3);  // 003294C0 call [edi+0x04]
    c.ecx = R32(c.esi + 0x34u);  // 003294C3 mov ecx, [esi+0x34]
    c.edi = R32(c.esi);  // 003294C6 mov edi, [esi]
    Push(c, 0x0u);  // 003294C8 push 0x00
    Push(c, c.ecx);  // 003294CA push ecx
    c.ebx = 0x82C84Cu;  // 003294CB mov ebx, 0x82C84C
    CallAt(c, 0x003215C0, 0x003294D5);  // 003294D0 call 0x003215C0
    Push(c, c.eax);  // 003294D5 push eax
    Push(c, 0x1u);  // 003294D6 push 0x01
    c.ecx = c.esi;  // 003294D8 mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x003294DD);  // 003294DA call [edi+0x04]
    c.edx = R32(c.esi + 0x34u);  // 003294DD mov edx, [esi+0x34]
    c.edi = R32(c.esi);  // 003294E0 mov edi, [esi]
    Push(c, 0x0u);  // 003294E2 push 0x00
    Push(c, c.edx);  // 003294E4 push edx
    c.ebx = 0x82C83Cu;  // 003294E5 mov ebx, 0x82C83C
    CallAt(c, 0x003215C0, 0x003294EF);  // 003294EA call 0x003215C0
    Push(c, c.eax);  // 003294EF push eax
    Push(c, 0x2u);  // 003294F0 push 0x02
    c.ecx = c.esi;  // 003294F2 mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x003294F7);  // 003294F4 call [edi+0x04]
    c.eax = R32(c.esi + 0x34u);  // 003294F7 mov eax, [esi+0x34]
    c.edi = R32(c.esi);  // 003294FA mov edi, [esi]
    Push(c, 0x0u);  // 003294FC push 0x00
    Push(c, c.eax);  // 003294FE push eax
    c.ebx = 0x82C82Cu;  // 003294FF mov ebx, 0x82C82C
    CallAt(c, 0x003215C0, 0x00329509);  // 00329504 call 0x003215C0
    Push(c, c.eax);  // 00329509 push eax
    Push(c, 0x3u);  // 0032950A push 0x03
    c.ecx = c.esi;  // 0032950C mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x00329511);  // 0032950E call [edi+0x04]
    c.ecx = R32(c.esi + 0x34u);  // 00329511 mov ecx, [esi+0x34]
    c.edi = R32(c.esi);  // 00329514 mov edi, [esi]
    Push(c, 0x0u);  // 00329516 push 0x00
    Push(c, c.ecx);  // 00329518 push ecx
    c.ebx = 0x82C820u;  // 00329519 mov ebx, 0x82C820
    CallAt(c, 0x003215C0, 0x00329523);  // 0032951E call 0x003215C0
    Push(c, c.eax);  // 00329523 push eax
    Push(c, 0x4u);  // 00329524 push 0x04
    c.ecx = c.esi;  // 00329526 mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x0032952B);  // 00329528 call [edi+0x04]
    c.edx = R32(c.esi + 0x34u);  // 0032952B mov edx, [esi+0x34]
    c.edi = R32(c.esi);  // 0032952E mov edi, [esi]
    Push(c, 0x0u);  // 00329530 push 0x00
    Push(c, c.edx);  // 00329532 push edx
    c.ebx = 0x82C810u;  // 00329533 mov ebx, 0x82C810
    CallAt(c, 0x003215C0, 0x0032953D);  // 00329538 call 0x003215C0
    Push(c, c.eax);  // 0032953D push eax
    Push(c, 0x5u);  // 0032953E push 0x05
    c.ecx = c.esi;  // 00329540 mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x00329545);  // 00329542 call [edi+0x04]
    c.eax = R32(c.esi + 0x34u);  // 00329545 mov eax, [esi+0x34]
    c.edi = R32(c.esi);  // 00329548 mov edi, [esi]
    Push(c, 0x0u);  // 0032954A push 0x00
    Push(c, c.eax);  // 0032954C push eax
    c.ebx = 0x82C804u;  // 0032954D mov ebx, 0x82C804
    CallAt(c, 0x003215C0, 0x00329557);  // 00329552 call 0x003215C0
    Push(c, c.eax);  // 00329557 push eax
    Push(c, 0x6u);  // 00329558 push 0x06
    c.ecx = c.esi;  // 0032955A mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x0032955F);  // 0032955C call [edi+0x04]
    c.ecx = R32(c.esi + 0x34u);  // 0032955F mov ecx, [esi+0x34]
    c.edi = R32(c.esi);  // 00329562 mov edi, [esi]
    Push(c, 0x0u);  // 00329564 push 0x00
    Push(c, c.ecx);  // 00329566 push ecx
    c.ebx = 0x82C7F8u;  // 00329567 mov ebx, 0x82C7F8
    CallAt(c, 0x003215C0, 0x00329571);  // 0032956C call 0x003215C0
    Push(c, c.eax);  // 00329571 push eax
    Push(c, 0x7u);  // 00329572 push 0x07
    c.ecx = c.esi;  // 00329574 mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x00329579);  // 00329576 call [edi+0x04]
    c.edx = R32(c.esi + 0x34u);  // 00329579 mov edx, [esi+0x34]
    c.edi = R32(c.esi);  // 0032957C mov edi, [esi]
    Push(c, 0x0u);  // 0032957E push 0x00
    Push(c, c.edx);  // 00329580 push edx
    c.ebx = 0x82C7ECu;  // 00329581 mov ebx, 0x82C7EC
    CallAt(c, 0x003215C0, 0x0032958B);  // 00329586 call 0x003215C0
    Push(c, c.eax);  // 0032958B push eax
    Push(c, 0x8u);  // 0032958C push 0x08
    c.ecx = c.esi;  // 0032958E mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x00329593);  // 00329590 call [edi+0x04]
    c.eax = R32(c.esi + 0x34u);  // 00329593 mov eax, [esi+0x34]
    c.edi = R32(c.esi);  // 00329596 mov edi, [esi]
    Push(c, 0x0u);  // 00329598 push 0x00
    Push(c, c.eax);  // 0032959A push eax
    c.ebx = 0x82C7E0u;  // 0032959B mov ebx, 0x82C7E0
    CallAt(c, 0x003215C0, 0x003295A5);  // 003295A0 call 0x003215C0
    Push(c, c.eax);  // 003295A5 push eax
    Push(c, 0x9u);  // 003295A6 push 0x09
    c.ecx = c.esi;  // 003295A8 mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x003295AD);  // 003295AA call [edi+0x04]
    c.ecx = R32(c.esi + 0x34u);  // 003295AD mov ecx, [esi+0x34]
    c.edi = R32(c.esi);  // 003295B0 mov edi, [esi]
    Push(c, 0x0u);  // 003295B2 push 0x00
    Push(c, c.ecx);  // 003295B4 push ecx
    c.ebx = 0x82C7D0u;  // 003295B5 mov ebx, 0x82C7D0
    CallAt(c, 0x003215C0, 0x003295BF);  // 003295BA call 0x003215C0
    Push(c, c.eax);  // 003295BF push eax
    Push(c, 0xAu);  // 003295C0 push 0x0A
    c.ecx = c.esi;  // 003295C2 mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x003295C7);  // 003295C4 call [edi+0x04]
    c.edx = R32(c.esi + 0x34u);  // 003295C7 mov edx, [esi+0x34]
    c.edi = R32(c.esi);  // 003295CA mov edi, [esi]
    Push(c, 0x0u);  // 003295CC push 0x00
    Push(c, c.edx);  // 003295CE push edx
    c.ebx = 0x82C7C8u;  // 003295CF mov ebx, 0x82C7C8
    CallAt(c, 0x003215C0, 0x003295D9);  // 003295D4 call 0x003215C0
    Push(c, c.eax);  // 003295D9 push eax
    Push(c, 0xBu);  // 003295DA push 0x0B
    c.ecx = c.esi;  // 003295DC mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x003295E1);  // 003295DE call [edi+0x04]
    c.eax = R32(c.esi + 0x4u);  // 003295E1 mov eax, [esi+0x04]
    c.ecx = R32(c.eax);  // 003295E4 mov ecx, [eax]
    c.edx = R32(c.ecx);  // 003295E6 mov edx, [ecx]
    Push(c, 0x82C7B0u);  // 003295E8 push 0x82C7B0
    CallAt(c, R32(c.edx + 0x30u), 0x003295F0);  // 003295ED call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 003295F0 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x4u);  // 003295F3 mov ecx, [eax+0x04]
    c.edx = R32(c.ecx);  // 003295F6 mov edx, [ecx]
    Push(c, 0x82C798u);  // 003295F8 push 0x82C798
    CallAt(c, R32(c.edx + 0x30u), 0x00329600);  // 003295FD call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 00329600 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x8u);  // 00329603 mov ecx, [eax+0x08]
    c.edx = R32(c.ecx);  // 00329606 mov edx, [ecx]
    Push(c, 0x82C780u);  // 00329608 push 0x82C780
    CallAt(c, R32(c.edx + 0x30u), 0x00329610);  // 0032960D call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 00329610 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0xCu);  // 00329613 mov ecx, [eax+0x0C]
    c.edx = R32(c.ecx);  // 00329616 mov edx, [ecx]
    Push(c, 0x82C768u);  // 00329618 push 0x82C768
    CallAt(c, R32(c.edx + 0x30u), 0x00329620);  // 0032961D call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 00329620 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x10u);  // 00329623 mov ecx, [eax+0x10]
    c.edx = R32(c.ecx);  // 00329626 mov edx, [ecx]
    Push(c, 0x82C750u);  // 00329628 push 0x82C750
    CallAt(c, R32(c.edx + 0x30u), 0x00329630);  // 0032962D call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 00329630 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x14u);  // 00329633 mov ecx, [eax+0x14]
    c.edx = R32(c.ecx);  // 00329636 mov edx, [ecx]
    Push(c, 0x82C734u);  // 00329638 push 0x82C734
    CallAt(c, R32(c.edx + 0x30u), 0x00329640);  // 0032963D call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 00329640 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x18u);  // 00329643 mov ecx, [eax+0x18]
    c.edx = R32(c.ecx);  // 00329646 mov edx, [ecx]
    Push(c, 0x82C720u);  // 00329648 push 0x82C720
    CallAt(c, R32(c.edx + 0x30u), 0x00329650);  // 0032964D call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 00329650 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x1Cu);  // 00329653 mov ecx, [eax+0x1C]
    c.edx = R32(c.ecx);  // 00329656 mov edx, [ecx]
    Push(c, 0x82C708u);  // 00329658 push 0x82C708
    CallAt(c, R32(c.edx + 0x30u), 0x00329660);  // 0032965D call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 00329660 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x20u);  // 00329663 mov ecx, [eax+0x20]
    c.edx = R32(c.ecx);  // 00329666 mov edx, [ecx]
    Push(c, 0x82C6F0u);  // 00329668 push 0x82C6F0
    CallAt(c, R32(c.edx + 0x30u), 0x00329670);  // 0032966D call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 00329670 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x24u);  // 00329673 mov ecx, [eax+0x24]
    c.edx = R32(c.ecx);  // 00329676 mov edx, [ecx]
    Push(c, 0x82C6D8u);  // 00329678 push 0x82C6D8
    CallAt(c, R32(c.edx + 0x30u), 0x00329680);  // 0032967D call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 00329680 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00329683 mov ecx, [eax+0x28]
    c.edx = R32(c.ecx);  // 00329686 mov edx, [ecx]
    Push(c, 0x82C6BCu);  // 00329688 push 0x82C6BC
    CallAt(c, R32(c.edx + 0x30u), 0x00329690);  // 0032968D call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 00329690 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x2Cu);  // 00329693 mov ecx, [eax+0x2C]
    c.edx = R32(c.ecx);  // 00329696 mov edx, [ecx]
    Push(c, 0x82C6ACu);  // 00329698 push 0x82C6AC
    CallAt(c, R32(c.edx + 0x30u), 0x003296A0);  // 0032969D call [edx+0x30]
    c.edi = 0u;  // 003296A0 xor edi, edi
loc_003296A2:
    c.eax = R32(c.esi + 0x4u);  // 003296A2 mov eax, [esi+0x04]
    c.ecx = R32(c.edi + c.eax * 1);  // 003296A5 mov ecx, [edi+eax*1]
    c.edx = R32(c.ecx);  // 003296A8 mov edx, [ecx]
    Push(c, 0x3F333333u);  // 003296AA push 0x3F333333
    CallAt(c, R32(c.edx + 0x5Cu), 0x003296B2);  // 003296AF call [edx+0x5C]
    c.edi = c.edi + 0x4u;  // 003296B2 add edi, 0x04
    if (int32_t(c.edi) < int32_t(0x30u)) goto loc_003296A2;  // 003296B8 jl 0x003296A2
    c.eax = R32(c.esi + 0x34u);  // 003296BA mov eax, [esi+0x34]
    Push(c, c.eax);  // 003296BD push eax
    c.ebx = 0x82C69Cu;  // 003296BE mov ebx, 0x82C69C
    c.edi = c.esi + 0x38u;  // 003296C3 lea edi, [esi+0x38]
    CallAt(c, 0x003215C0, 0x003296CB);  // 003296C6 call 0x003215C0
    c.ecx = R32(c.esi + 0x34u);  // 003296CB mov ecx, [esi+0x34]
    Push(c, c.ecx);  // 003296CE push ecx
    c.ebx = 0x82C68Cu;  // 003296CF mov ebx, 0x82C68C
    W32(c.edi, c.eax);  // 003296D4 mov [edi], eax
    CallAt(c, 0x003215C0, 0x003296DB);  // 003296D6 call 0x003215C0
    c.edx = R32(c.esi + 0x34u);  // 003296DB mov edx, [esi+0x34]
    Push(c, c.edx);  // 003296DE push edx
    c.ebx = 0x82C680u;  // 003296DF mov ebx, 0x82C680
    W32(c.esi + 0x3Cu, c.eax);  // 003296E4 mov [esi+0x3C], eax
    CallAt(c, 0x003215C0, 0x003296EC);  // 003296E7 call 0x003215C0
    W32(c.esi + 0x40u, c.eax);  // 003296EC mov [esi+0x40], eax
    c.eax = R32(c.esi + 0x34u);  // 003296EF mov eax, [esi+0x34]
    Push(c, c.eax);  // 003296F2 push eax
    c.ebx = 0x82C670u;  // 003296F3 mov ebx, 0x82C670
    CallAt(c, 0x003215C0, 0x003296FD);  // 003296F8 call 0x003215C0
    c.ecx = R32(c.esi + 0x34u);  // 003296FD mov ecx, [esi+0x34]
    Push(c, c.ecx);  // 00329700 push ecx
    c.ebx = 0x82C660u;  // 00329701 mov ebx, 0x82C660
    W32(c.esi + 0x44u, c.eax);  // 00329706 mov [esi+0x44], eax
    CallAt(c, 0x003215C0, 0x0032970E);  // 00329709 call 0x003215C0
    c.edx = R32(c.esi + 0x34u);  // 0032970E mov edx, [esi+0x34]
    Push(c, c.edx);  // 00329711 push edx
    c.ebx = 0x82C64Cu;  // 00329712 mov ebx, 0x82C64C
    W32(c.esi + 0x48u, c.eax);  // 00329717 mov [esi+0x48], eax
    CallAt(c, 0x003215C0, 0x0032971F);  // 0032971A call 0x003215C0
    W32(c.esi + 0x4Cu, c.eax);  // 0032971F mov [esi+0x4C], eax
    c.eax = R32(c.esi + 0x34u);  // 00329722 mov eax, [esi+0x34]
    Push(c, c.eax);  // 00329725 push eax
    c.ebx = 0x82C63Cu;  // 00329726 mov ebx, 0x82C63C
    CallAt(c, 0x003215C0, 0x00329730);  // 0032972B call 0x003215C0
    W32(c.esi + 0x50u, c.eax);  // 00329730 mov [esi+0x50], eax
    c.ebx = 0x7u;  // 00329733 mov ebx, 0x07
    goto loc_00329740;  // 00329738 jmp 0x00329740
loc_00329740:
    c.ecx = R32(c.edi);  // 00329740 mov ecx, [edi]
    c.edx = R32(c.ecx);  // 00329742 mov edx, [ecx]
    Push(c, 0x3F333333u);  // 00329744 push 0x3F333333
    CallAt(c, R32(c.edx + 0x60u), 0x0032974C);  // 00329749 call [edx+0x60]
    c.edi = c.edi + 0x4u;  // 0032974C add edi, 0x04
    c.ebx = c.ebx - 1u;  // 0032974F dec ebx
    if (c.ebx != 0) goto loc_00329740;  // 00329750 jnz 0x00329740
    c.eax = R32(c.esi + 0x34u);  // 00329752 mov eax, [esi+0x34]
    Push(c, 0x82C634u);  // 00329755 push 0x82C634
    CallAt(c, 0x00321650, 0x0032975F);  // 0032975A call 0x00321650
    W32(c.esi + 0x54u, c.eax);  // 0032975F mov [esi+0x54], eax
    c.eax = R32(c.esi + 0x34u);  // 00329762 mov eax, [esi+0x34]
    Push(c, 0x82C62Cu);  // 00329765 push 0x82C62C
    CallAt(c, 0x00321650, 0x0032976F);  // 0032976A call 0x00321650
    W32(c.esi + 0x5Cu, c.eax);  // 0032976F mov [esi+0x5C], eax
    c.eax = R32(c.esi + 0x34u);  // 00329772 mov eax, [esi+0x34]
    Push(c, 0x82C624u);  // 00329775 push 0x82C624
    CallAt(c, 0x00321650, 0x0032977F);  // 0032977A call 0x00321650
    W32(c.esi + 0x64u, c.eax);  // 0032977F mov [esi+0x64], eax
    c.eax = R32(c.esi + 0x34u);  // 00329782 mov eax, [esi+0x34]
    Push(c, 0x82C61Cu);  // 00329785 push 0x82C61C
    CallAt(c, 0x00321650, 0x0032978F);  // 0032978A call 0x00321650
    W32(c.esi + 0x6Cu, c.eax);  // 0032978F mov [esi+0x6C], eax
    c.eax = R32(c.esi + 0x34u);  // 00329792 mov eax, [esi+0x34]
    Push(c, 0x82C614u);  // 00329795 push 0x82C614
    CallAt(c, 0x00321650, 0x0032979F);  // 0032979A call 0x00321650
    W32(c.esi + 0x74u, c.eax);  // 0032979F mov [esi+0x74], eax
    c.eax = R32(c.esi + 0x34u);  // 003297A2 mov eax, [esi+0x34]
    Push(c, 0x82C60Cu);  // 003297A5 push 0x82C60C
    CallAt(c, 0x00321650, 0x003297AF);  // 003297AA call 0x00321650
    W32(c.esi + 0x7Cu, c.eax);  // 003297AF mov [esi+0x7C], eax
    c.eax = R32(c.esi + 0x34u);  // 003297B2 mov eax, [esi+0x34]
    Push(c, 0x82C604u);  // 003297B5 push 0x82C604
    CallAt(c, 0x00321650, 0x003297BF);  // 003297BA call 0x00321650
    W32(c.esi + 0x84u, c.eax);  // 003297BF mov [esi+0x84], eax
    c.eax = R32(c.esi + 0x34u);  // 003297C5 mov eax, [esi+0x34]
    Push(c, 0x82C5FCu);  // 003297C8 push 0x82C5FC
    CallAt(c, 0x00321650, 0x003297D2);  // 003297CD call 0x00321650
    W32(c.esi + 0x58u, c.eax);  // 003297D2 mov [esi+0x58], eax
    c.eax = R32(c.esi + 0x34u);  // 003297D5 mov eax, [esi+0x34]
    Push(c, 0x82C5F4u);  // 003297D8 push 0x82C5F4
    CallAt(c, 0x00321650, 0x003297E2);  // 003297DD call 0x00321650
    W32(c.esi + 0x60u, c.eax);  // 003297E2 mov [esi+0x60], eax
    c.eax = R32(c.esi + 0x34u);  // 003297E5 mov eax, [esi+0x34]
    Push(c, 0x82C5ECu);  // 003297E8 push 0x82C5EC
    CallAt(c, 0x00321650, 0x003297F2);  // 003297ED call 0x00321650
    W32(c.esi + 0x68u, c.eax);  // 003297F2 mov [esi+0x68], eax
    c.eax = R32(c.esi + 0x34u);  // 003297F5 mov eax, [esi+0x34]
    Push(c, 0x82C5E4u);  // 003297F8 push 0x82C5E4
    CallAt(c, 0x00321650, 0x00329802);  // 003297FD call 0x00321650
    W32(c.esi + 0x70u, c.eax);  // 00329802 mov [esi+0x70], eax
    c.eax = R32(c.esi + 0x34u);  // 00329805 mov eax, [esi+0x34]
    Push(c, 0x82C5DCu);  // 00329808 push 0x82C5DC
    CallAt(c, 0x00321650, 0x00329812);  // 0032980D call 0x00321650
    W32(c.esi + 0x78u, c.eax);  // 00329812 mov [esi+0x78], eax
    c.eax = R32(c.esi + 0x34u);  // 00329815 mov eax, [esi+0x34]
    Push(c, 0x82C5D4u);  // 00329818 push 0x82C5D4
    CallAt(c, 0x00321650, 0x00329822);  // 0032981D call 0x00321650
    W32(c.esi + 0x80u, c.eax);  // 00329822 mov [esi+0x80], eax
    c.eax = R32(c.esi + 0x34u);  // 00329828 mov eax, [esi+0x34]
    Push(c, 0x82C5CCu);  // 0032982B push 0x82C5CC
    CallAt(c, 0x00321650, 0x00329835);  // 00329830 call 0x00321650
    c.ecx = R32(c.esi + 0x54u);  // 00329835 mov ecx, [esi+0x54]
    c.edx = c.esp + 0x8u;  // 00329838 lea edx, [esp+0x08]
    W32(c.esi + 0x88u, c.eax);  // 0032983C mov [esi+0x88], eax
    c.eax = R32(c.ecx);  // 00329842 mov eax, [ecx]
    Push(c, c.edx);  // 00329844 push edx
    CallAt(c, R32(c.eax + 0xACu), 0x0032984B);  // 00329845 call [eax+0xAC]
    c.eax = R32(c.eax);  // 0032984B mov eax, [eax]
    W32(c.esi + 0xB4u, c.eax);  // 0032984D mov [esi+0xB4], eax
    c.eax = R32(c.esi + 0x34u);  // 00329853 mov eax, [esi+0x34]
    Push(c, 0x82C5BCu);  // 00329856 push 0x82C5BC
    CallAt(c, 0x00321650, 0x00329860);  // 0032985B call 0x00321650
    W32(c.esi + 0x8Cu, c.eax);  // 00329860 mov [esi+0x8C], eax
    c.eax = R32(c.esi + 0x34u);  // 00329866 mov eax, [esi+0x34]
    Push(c, 0x82C5ACu);  // 00329869 push 0x82C5AC
    CallAt(c, 0x00321650, 0x00329873);  // 0032986E call 0x00321650
    W32(c.esi + 0x90u, c.eax);  // 00329873 mov [esi+0x90], eax
    c.eax = R32(c.esi + 0x34u);  // 00329879 mov eax, [esi+0x34]
    Push(c, 0x82C598u);  // 0032987C push 0x82C598
    CallAt(c, 0x00321650, 0x00329886);  // 00329881 call 0x00321650
    c.ecx = R32(c.esi + 0x34u);  // 00329886 mov ecx, [esi+0x34]
    Push(c, c.ecx);  // 00329889 push ecx
    c.ebx = 0x82C910u;  // 0032988A mov ebx, 0x82C910
    W32(c.esi + 0x94u, c.eax);  // 0032988F mov [esi+0x94], eax
    CallAt(c, 0x003215C0, 0x0032989A);  // 00329895 call 0x003215C0
    c.edi = c.eax;  // 0032989A mov edi, eax
    Push(c, 0x98u);  // 0032989C push 0x98
    CallAt(c, 0x00042C10, 0x003298A6);  // 003298A1 call 0x00042C10
    c.ebx = c.eax;  // 003298A6 mov ebx, eax
    c.esp = c.esp + 0x4u;  // 003298A8 add esp, 0x04
    if (c.ebx != 0) {  // 003298AD jz 0x00329906
        c.edx = R32(c.edi);  // 003298AF mov edx, [edi]
        c.eax = c.esp + 0x8u;  // 003298B1 lea eax, [esp+0x08]
        Push(c, c.eax);  // 003298B5 push eax
        c.ecx = c.edi;  // 003298B6 mov ecx, edi
        CallAt(c, R32(c.edx + 0xB4u), 0x003298BE);  // 003298B8 call [edx+0xB4]
        c.ecx = R32(c.eax);  // 003298BE mov ecx, [eax]
        c.edx = R32(c.edi);  // 003298C0 mov edx, [edi]
        Push(c, c.ecx);  // 003298C2 push ecx
        c.ecx = c.edi;  // 003298C3 mov ecx, edi
        CallAt(c, R32(c.edx + 0xA4u), 0x003298CB);  // 003298C5 call [edx+0xA4]
        c.eax = R32(c.edi);  // 003298CB mov eax, [edi]
        Push(c, c.ecx);  // 003298CD push ecx
        FstpF(c, c.esp);  // 003298CE fstp [esp]
        Push(c, 0x0u);  // 003298D1 push 0x00
        Push(c, 0x0u);  // 003298D3 push 0x00
        c.ecx = c.edi;  // 003298D5 mov ecx, edi
        CallAt(c, R32(c.eax + 0xCCu), 0x003298DD);  // 003298D7 call [eax+0xCC]
        c.edx = R32(c.edi);  // 003298DD mov edx, [edi]
        Push(c, c.ecx);  // 003298DF push ecx
        c.ecx = c.edi;  // 003298E0 mov ecx, edi
        FstpF(c, c.esp);  // 003298E2 fstp [esp]
        CallAt(c, R32(c.edx + 0xC8u), 0x003298EB);  // 003298E5 call [edx+0xC8]
        c.eax = R32(c.edi);  // 003298EB mov eax, [edi]
        Push(c, c.ecx);  // 003298ED push ecx
        c.ecx = c.edi;  // 003298EE mov ecx, edi
        FstpF(c, c.esp);  // 003298F0 fstp [esp]
        CallAt(c, R32(c.eax + 0xB0u), 0x003298F9);  // 003298F3 call [eax+0xB0]
        Push(c, c.eax);  // 003298F9 push eax
        Push(c, c.ebx);  // 003298FA push ebx
        c.ecx = 0u;  // 003298FB xor ecx, ecx
        c.edx = 0u;  // 003298FD xor edx, edx
        CallAt(c, 0x00320690, 0x00329904);  // 003298FF call 0x00320690
        goto loc_00329908;  // 00329904 jmp 0x00329908
    }
    c.eax = 0u;  // 00329906 xor eax, eax
loc_00329908:
    W32(c.esi + 0x98u, c.eax);  // 00329908 mov [esi+0x98], eax
    c.edx = R32(c.eax);  // 0032990E mov edx, [eax]
    Push(c, 0x1u);  // 00329910 push 0x01
    c.ecx = c.eax;  // 00329912 mov ecx, eax
    CallAt(c, R32(c.edx + 0x13Cu), 0x0032991A);  // 00329914 call [edx+0x13C]
    c.ecx = R32(c.esi + 0x98u);  // 0032991A mov ecx, [esi+0x98]
    c.eax = R32(c.ecx);  // 00329920 mov eax, [ecx]
    Push(c, 0x82C580u);  // 00329922 push 0x82C580
    CallAt(c, R32(c.eax + 0x6Cu), 0x0032992A);  // 00329927 call [eax+0x6C]
    c.ecx = R32(c.esi + 0x34u);  // 0032992A mov ecx, [esi+0x34]
    Push(c, c.ecx);  // 0032992D push ecx
    c.ebx = 0x82C8E8u;  // 0032992E mov ebx, 0x82C8E8
    CallAt(c, 0x003215C0, 0x00329938);  // 00329933 call 0x003215C0
    Push(c, 0x98u);  // 00329938 push 0x98
    c.edi = c.eax;  // 0032993D mov edi, eax
    CallAt(c, 0x00042C10, 0x00329944);  // 0032993F call 0x00042C10
    c.ebx = c.eax;  // 00329944 mov ebx, eax
    c.esp = c.esp + 0x4u;  // 00329946 add esp, 0x04
    if (c.ebx != 0) {  // 0032994B jz 0x003299A4
        c.edx = R32(c.edi);  // 0032994D mov edx, [edi]
        c.eax = c.esp + 0x8u;  // 0032994F lea eax, [esp+0x08]
        Push(c, c.eax);  // 00329953 push eax
        c.ecx = c.edi;  // 00329954 mov ecx, edi
        CallAt(c, R32(c.edx + 0xB4u), 0x0032995C);  // 00329956 call [edx+0xB4]
        c.ecx = R32(c.eax);  // 0032995C mov ecx, [eax]
        c.edx = R32(c.edi);  // 0032995E mov edx, [edi]
        Push(c, c.ecx);  // 00329960 push ecx
        c.ecx = c.edi;  // 00329961 mov ecx, edi
        CallAt(c, R32(c.edx + 0xA4u), 0x00329969);  // 00329963 call [edx+0xA4]
        c.eax = R32(c.edi);  // 00329969 mov eax, [edi]
        Push(c, c.ecx);  // 0032996B push ecx
        FstpF(c, c.esp);  // 0032996C fstp [esp]
        Push(c, 0x0u);  // 0032996F push 0x00
        Push(c, 0x0u);  // 00329971 push 0x00
        c.ecx = c.edi;  // 00329973 mov ecx, edi
        CallAt(c, R32(c.eax + 0xCCu), 0x0032997B);  // 00329975 call [eax+0xCC]
        c.edx = R32(c.edi);  // 0032997B mov edx, [edi]
        Push(c, c.ecx);  // 0032997D push ecx
        c.ecx = c.edi;  // 0032997E mov ecx, edi
        FstpF(c, c.esp);  // 00329980 fstp [esp]
        CallAt(c, R32(c.edx + 0xC8u), 0x00329989);  // 00329983 call [edx+0xC8]
        c.eax = R32(c.edi);  // 00329989 mov eax, [edi]
        Push(c, c.ecx);  // 0032998B push ecx
        c.ecx = c.edi;  // 0032998C mov ecx, edi
        FstpF(c, c.esp);  // 0032998E fstp [esp]
        CallAt(c, R32(c.eax + 0xB0u), 0x00329997);  // 00329991 call [eax+0xB0]
        Push(c, c.eax);  // 00329997 push eax
        Push(c, c.ebx);  // 00329998 push ebx
        c.ecx = 0u;  // 00329999 xor ecx, ecx
        c.edx = 0u;  // 0032999B xor edx, edx
        CallAt(c, 0x00320690, 0x003299A2);  // 0032999D call 0x00320690
        goto loc_003299A6;  // 003299A2 jmp 0x003299A6
    }
    c.eax = 0u;  // 003299A4 xor eax, eax
loc_003299A6:
    W32(c.esi + 0x9Cu, c.eax);  // 003299A6 mov [esi+0x9C], eax
    c.edx = R32(c.eax);  // 003299AC mov edx, [eax]
    Push(c, 0x1u);  // 003299AE push 0x01
    c.ecx = c.eax;  // 003299B0 mov ecx, eax
    CallAt(c, R32(c.edx + 0x13Cu), 0x003299B8);  // 003299B2 call [edx+0x13C]
    c.ecx = R32(c.esi + 0x9Cu);  // 003299B8 mov ecx, [esi+0x9C]
    c.eax = R32(c.ecx);  // 003299BE mov eax, [ecx]
    Push(c, 0x82CA0Cu);  // 003299C0 push 0x82CA0C
    CallAt(c, R32(c.eax + 0x6Cu), 0x003299C8);  // 003299C5 call [eax+0x6C]
    c.ecx = R32(c.esi + 0x34u);  // 003299C8 mov ecx, [esi+0x34]
    Push(c, c.ecx);  // 003299CB push ecx
    c.ebx = 0x82C574u;  // 003299CC mov ebx, 0x82C574
    CallAt(c, 0x003215C0, 0x003299D6);  // 003299D1 call 0x003215C0
    Push(c, 0x98u);  // 003299D6 push 0x98
    c.edi = c.eax;  // 003299DB mov edi, eax
    CallAt(c, 0x00042C10, 0x003299E2);  // 003299DD call 0x00042C10
    c.ebx = c.eax;  // 003299E2 mov ebx, eax
    c.esp = c.esp + 0x4u;  // 003299E4 add esp, 0x04
    if (c.ebx != 0) {  // 003299E9 jz 0x00329A42
        c.edx = R32(c.edi);  // 003299EB mov edx, [edi]
        c.eax = c.esp + 0x8u;  // 003299ED lea eax, [esp+0x08]
        Push(c, c.eax);  // 003299F1 push eax
        c.ecx = c.edi;  // 003299F2 mov ecx, edi
        CallAt(c, R32(c.edx + 0xB4u), 0x003299FA);  // 003299F4 call [edx+0xB4]
        c.ecx = R32(c.eax);  // 003299FA mov ecx, [eax]
        c.edx = R32(c.edi);  // 003299FC mov edx, [edi]
        Push(c, c.ecx);  // 003299FE push ecx
        c.ecx = c.edi;  // 003299FF mov ecx, edi
        CallAt(c, R32(c.edx + 0xA4u), 0x00329A07);  // 00329A01 call [edx+0xA4]
        c.eax = R32(c.edi);  // 00329A07 mov eax, [edi]
        Push(c, c.ecx);  // 00329A09 push ecx
        FstpF(c, c.esp);  // 00329A0A fstp [esp]
        Push(c, 0x0u);  // 00329A0D push 0x00
        Push(c, 0x0u);  // 00329A0F push 0x00
        c.ecx = c.edi;  // 00329A11 mov ecx, edi
        CallAt(c, R32(c.eax + 0xCCu), 0x00329A19);  // 00329A13 call [eax+0xCC]
        c.edx = R32(c.edi);  // 00329A19 mov edx, [edi]
        Push(c, c.ecx);  // 00329A1B push ecx
        c.ecx = c.edi;  // 00329A1C mov ecx, edi
        FstpF(c, c.esp);  // 00329A1E fstp [esp]
        CallAt(c, R32(c.edx + 0xC8u), 0x00329A27);  // 00329A21 call [edx+0xC8]
        c.eax = R32(c.edi);  // 00329A27 mov eax, [edi]
        Push(c, c.ecx);  // 00329A29 push ecx
        c.ecx = c.edi;  // 00329A2A mov ecx, edi
        FstpF(c, c.esp);  // 00329A2C fstp [esp]
        CallAt(c, R32(c.eax + 0xB0u), 0x00329A35);  // 00329A2F call [eax+0xB0]
        Push(c, c.eax);  // 00329A35 push eax
        Push(c, c.ebx);  // 00329A36 push ebx
        c.ecx = 0u;  // 00329A37 xor ecx, ecx
        c.edx = 0u;  // 00329A39 xor edx, edx
        CallAt(c, 0x00320690, 0x00329A40);  // 00329A3B call 0x00320690
        goto loc_00329A44;  // 00329A40 jmp 0x00329A44
    }
    c.eax = 0u;  // 00329A42 xor eax, eax
loc_00329A44:
    W32(c.esi + 0xA0u, c.eax);  // 00329A44 mov [esi+0xA0], eax
    c.edx = R32(c.eax);  // 00329A4A mov edx, [eax]
    Push(c, 0x1u);  // 00329A4C push 0x01
    c.ecx = c.eax;  // 00329A4E mov ecx, eax
    CallAt(c, R32(c.edx + 0x13Cu), 0x00329A56);  // 00329A50 call [edx+0x13C]
    c.ecx = R32(c.esi + 0xA0u);  // 00329A56 mov ecx, [esi+0xA0]
    c.eax = R32(c.ecx);  // 00329A5C mov eax, [ecx]
    Push(c, 0x82C560u);  // 00329A5E push 0x82C560
    CallAt(c, R32(c.eax + 0x6Cu), 0x00329A66);  // 00329A63 call [eax+0x6C]
    c.eax = R32(0x95F5DCu);  // 00329A66 mov eax, [0x0095F5DC]
    if (c.eax != 0) {  // 00329A6D jz 0x00329C43
        c.ecx = R32(c.esi + 0x4u);  // 00329A73 mov ecx, [esi+0x04]
        c.ecx = R32(c.ecx + 0x1Cu);  // 00329A76 mov ecx, [ecx+0x1C]
        c.edx = R32(c.ecx);  // 00329A79 mov edx, [ecx]
        Push(c, 0x1u);  // 00329A7B push 0x01
        CallAt(c, R32(c.edx + 0x20u), 0x00329A80);  // 00329A7D call [edx+0x20]
        c.ecx = R32(c.esi + 0x74u);  // 00329A80 mov ecx, [esi+0x74]
        c.eax = R32(c.ecx);  // 00329A83 mov eax, [ecx]
        Push(c, 0x0u);  // 00329A85 push 0x00
        CallAt(c, R32(c.eax + 0x7Cu), 0x00329A8A);  // 00329A87 call [eax+0x7C]
        c.ecx = R32(c.esi + 0x78u);  // 00329A8A mov ecx, [esi+0x78]
        c.edx = R32(c.ecx);  // 00329A8D mov edx, [ecx]
        Push(c, 0x0u);  // 00329A8F push 0x00
        CallAt(c, R32(c.edx + 0x7Cu), 0x00329A94);  // 00329A91 call [edx+0x7C]
        c.eax = R32(c.esi + 0x4u);  // 00329A94 mov eax, [esi+0x04]
        c.ecx = R32(c.eax + 0x1Cu);  // 00329A97 mov ecx, [eax+0x1C]
        c.edx = R32(c.ecx);  // 00329A9A mov edx, [ecx]
        Push(c, 0x82DFEBu);  // 00329A9C push 0x82DFEB
        CallAt(c, R32(c.edx + 0x34u), 0x00329AA4);  // 00329AA1 call [edx+0x34]
        c.ecx = R32(c.esi + 0x48u);  // 00329AA4 mov ecx, [esi+0x48]
        c.eax = R32(c.ecx);  // 00329AA7 mov eax, [ecx]
        Push(c, 0x82DFEBu);  // 00329AA9 push 0x82DFEB
        CallAt(c, R32(c.eax + 0x78u), 0x00329AB1);  // 00329AAE call [eax+0x78]
        c.ecx = R32(c.esi + 0x48u);  // 00329AB1 mov ecx, [esi+0x48]
        c.edx = R32(c.ecx);  // 00329AB4 mov edx, [ecx]
        Push(c, 0x0u);  // 00329AB6 push 0x00
        CallAt(c, R32(c.edx + 0x88u), 0x00329ABE);  // 00329AB8 call [edx+0x88]
        c.eax = R32(c.esi + 0x4u);  // 00329ABE mov eax, [esi+0x04]
        c.ecx = R32(c.eax + 0x20u);  // 00329AC1 mov ecx, [eax+0x20]
        c.edx = c.eax;  // 00329AC4 mov edx, eax
        c.edi = R32(c.edx + 0x20u);  // 00329AC6 mov edi, [edx+0x20]
        c.eax = R32(c.eax + 0x24u);  // 00329AC9 mov eax, [eax+0x24]
        c.edx = R32(c.ecx);  // 00329ACC mov edx, [ecx]
        c.ebx = R32(c.eax);  // 00329ACE mov ebx, [eax]
        CallAt(c, R32(c.edx + 0x70u), 0x00329AD3);  // 00329AD0 call [edx+0x70]
        c.eax = R32(c.edi);  // 00329AD3 mov eax, [edi]
        Push(c, c.ecx);  // 00329AD5 push ecx
        c.ecx = c.edi;  // 00329AD6 mov ecx, edi
        FstpF(c, c.esp);  // 00329AD8 fstp [esp]
        CallAt(c, R32(c.eax + 0x6Cu), 0x00329ADE);  // 00329ADB call [eax+0x6C]
        Push(c, c.ecx);  // 00329ADE push ecx
        c.ecx = R32(c.esi + 0x4u);  // 00329ADF mov ecx, [esi+0x04]
        FstpF(c, c.esp);  // 00329AE2 fstp [esp]
        c.ecx = R32(c.ecx + 0x24u);  // 00329AE5 mov ecx, [ecx+0x24]
        CallAt(c, R32(c.ebx + 0x2Cu), 0x00329AEB);  // 00329AE8 call [ebx+0x2C]
        c.eax = R32(c.esi + 0x4u);  // 00329AEB mov eax, [esi+0x04]
        c.ecx = R32(c.eax + 0x1Cu);  // 00329AEE mov ecx, [eax+0x1C]
        c.edx = c.eax;  // 00329AF1 mov edx, eax
        c.edi = R32(c.edx + 0x1Cu);  // 00329AF3 mov edi, [edx+0x1C]
        c.eax = R32(c.eax + 0x20u);  // 00329AF6 mov eax, [eax+0x20]
        c.edx = R32(c.ecx);  // 00329AF9 mov edx, [ecx]
        c.ebx = R32(c.eax);  // 00329AFB mov ebx, [eax]
        CallAt(c, R32(c.edx + 0x70u), 0x00329B00);  // 00329AFD call [edx+0x70]
        c.eax = R32(c.edi);  // 00329B00 mov eax, [edi]
        Push(c, c.ecx);  // 00329B02 push ecx
        c.ecx = c.edi;  // 00329B03 mov ecx, edi
        FstpF(c, c.esp);  // 00329B05 fstp [esp]
        CallAt(c, R32(c.eax + 0x6Cu), 0x00329B0B);  // 00329B08 call [eax+0x6C]
        Push(c, c.ecx);  // 00329B0B push ecx
        c.ecx = R32(c.esi + 0x4u);  // 00329B0C mov ecx, [esi+0x04]
        FstpF(c, c.esp);  // 00329B0F fstp [esp]
        c.ecx = R32(c.ecx + 0x20u);  // 00329B12 mov ecx, [ecx+0x20]
        CallAt(c, R32(c.ebx + 0x2Cu), 0x00329B18);  // 00329B15 call [ebx+0x2C]
        c.edx = R32(c.esi + 0x7Cu);  // 00329B18 mov edx, [esi+0x7C]
        c.eax = R32(c.esi + 0x84u);  // 00329B1B mov eax, [esi+0x84]
        c.ebx = R32(c.eax);  // 00329B21 mov ebx, [eax]
        c.edi = c.edx;  // 00329B23 mov edi, edx
        W32(c.esp + 0x8u, c.edx);  // 00329B25 mov [esp+0x08], edx
        c.edx = R32(c.edi);  // 00329B29 mov edx, [edi]
        c.ecx = c.edi;  // 00329B2B mov ecx, edi
        CallAt(c, R32(c.edx + 0xA0u), 0x00329B33);  // 00329B2D call [edx+0xA0]
        c.eax = R32(c.edi);  // 00329B33 mov eax, [edi]
        Push(c, c.ecx);  // 00329B35 push ecx
        c.ecx = c.edi;  // 00329B36 mov ecx, edi
        FstpF(c, c.esp);  // 00329B38 fstp [esp]
        CallAt(c, R32(c.eax + 0x9Cu), 0x00329B41);  // 00329B3B call [eax+0x9C]
        Push(c, c.ecx);  // 00329B41 push ecx
        c.ecx = R32(c.esi + 0x84u);  // 00329B42 mov ecx, [esi+0x84]
        FstpF(c, c.esp);  // 00329B48 fstp [esp]
        CallAt(c, R32(c.ebx + 0x8Cu), 0x00329B51);  // 00329B4B call [ebx+0x8C]
        c.ecx = R32(c.esi + 0x80u);  // 00329B51 mov ecx, [esi+0x80]
        W32(c.esp + 0x8u, c.ecx);  // 00329B57 mov [esp+0x08], ecx
        c.edx = R32(c.esi + 0x88u);  // 00329B5B mov edx, [esi+0x88]
        c.ebx = R32(c.edx);  // 00329B61 mov ebx, [edx]
        c.edi = c.ecx;  // 00329B63 mov edi, ecx
        c.eax = R32(c.edi);  // 00329B65 mov eax, [edi]
        CallAt(c, R32(c.eax + 0xA0u), 0x00329B6D);  // 00329B67 call [eax+0xA0]
        c.edx = R32(c.edi);  // 00329B6D mov edx, [edi]
        Push(c, c.ecx);  // 00329B6F push ecx
        c.ecx = c.edi;  // 00329B70 mov ecx, edi
        FstpF(c, c.esp);  // 00329B72 fstp [esp]
        CallAt(c, R32(c.edx + 0x9Cu), 0x00329B7B);  // 00329B75 call [edx+0x9C]
        Push(c, c.ecx);  // 00329B7B push ecx
        c.ecx = R32(c.esi + 0x88u);  // 00329B7C mov ecx, [esi+0x88]
        FstpF(c, c.esp);  // 00329B82 fstp [esp]
        CallAt(c, R32(c.ebx + 0x8Cu), 0x00329B8B);  // 00329B85 call [ebx+0x8C]
        c.edi = R32(c.esi + 0x74u);  // 00329B8B mov edi, [esi+0x74]
        c.eax = R32(c.esi + 0x7Cu);  // 00329B8E mov eax, [esi+0x7C]
        c.edx = R32(c.edi);  // 00329B91 mov edx, [edi]
        c.ebx = R32(c.eax);  // 00329B93 mov ebx, [eax]
        c.ecx = c.edi;  // 00329B95 mov ecx, edi
        CallAt(c, R32(c.edx + 0xA0u), 0x00329B9D);  // 00329B97 call [edx+0xA0]
        c.eax = R32(c.edi);  // 00329B9D mov eax, [edi]
        Push(c, c.ecx);  // 00329B9F push ecx
        c.ecx = c.edi;  // 00329BA0 mov ecx, edi
        FstpF(c, c.esp);  // 00329BA2 fstp [esp]
        CallAt(c, R32(c.eax + 0x9Cu), 0x00329BAB);  // 00329BA5 call [eax+0x9C]
        Push(c, c.ecx);  // 00329BAB push ecx
        c.ecx = R32(c.esi + 0x7Cu);  // 00329BAC mov ecx, [esi+0x7C]
        FstpF(c, c.esp);  // 00329BAF fstp [esp]
        CallAt(c, R32(c.ebx + 0x8Cu), 0x00329BB8);  // 00329BB2 call [ebx+0x8C]
        c.ecx = R32(c.esi + 0x80u);  // 00329BB8 mov ecx, [esi+0x80]
        c.edi = R32(c.esi + 0x78u);  // 00329BBE mov edi, [esi+0x78]
        c.ebx = R32(c.ecx);  // 00329BC1 mov ebx, [ecx]
        c.edx = R32(c.edi);  // 00329BC3 mov edx, [edi]
        c.ecx = c.edi;  // 00329BC5 mov ecx, edi
        CallAt(c, R32(c.edx + 0xA0u), 0x00329BCD);  // 00329BC7 call [edx+0xA0]
        c.eax = R32(c.edi);  // 00329BCD mov eax, [edi]
        Push(c, c.ecx);  // 00329BCF push ecx
        c.ecx = c.edi;  // 00329BD0 mov ecx, edi
        FstpF(c, c.esp);  // 00329BD2 fstp [esp]
        CallAt(c, R32(c.eax + 0x9Cu), 0x00329BDB);  // 00329BD5 call [eax+0x9C]
        Push(c, c.ecx);  // 00329BDB push ecx
        c.ecx = R32(c.esi + 0x80u);  // 00329BDC mov ecx, [esi+0x80]
        FstpF(c, c.esp);  // 00329BE2 fstp [esp]
        CallAt(c, R32(c.ebx + 0x8Cu), 0x00329BEB);  // 00329BE5 call [ebx+0x8C]
        c.ecx = R32(c.esi + 0x4Cu);  // 00329BEB mov ecx, [esi+0x4C]
        c.edx = R32(c.esi + 0x50u);  // 00329BEE mov edx, [esi+0x50]
        c.ebx = R32(c.edx);  // 00329BF1 mov ebx, [edx]
        c.edi = c.ecx;  // 00329BF3 mov edi, ecx
        c.eax = R32(c.edi);  // 00329BF5 mov eax, [edi]
        W32(c.esp + 0x8u, c.ecx);  // 00329BF7 mov [esp+0x08], ecx
        CallAt(c, R32(c.eax + 0xCCu), 0x00329C01);  // 00329BFB call [eax+0xCC]
        c.edx = R32(c.edi);  // 00329C01 mov edx, [edi]
        Push(c, c.ecx);  // 00329C03 push ecx
        c.ecx = c.edi;  // 00329C04 mov ecx, edi
        FstpF(c, c.esp);  // 00329C06 fstp [esp]
        CallAt(c, R32(c.edx + 0xC8u), 0x00329C0F);  // 00329C09 call [edx+0xC8]
        Push(c, c.ecx);  // 00329C0F push ecx
        c.ecx = R32(c.esi + 0x50u);  // 00329C10 mov ecx, [esi+0x50]
        FstpF(c, c.esp);  // 00329C13 fstp [esp]
        CallAt(c, R32(c.ebx + 0x7Cu), 0x00329C19);  // 00329C16 call [ebx+0x7C]
        c.edi = R32(c.esi + 0x48u);  // 00329C19 mov edi, [esi+0x48]
        c.eax = R32(c.esi + 0x4Cu);  // 00329C1C mov eax, [esi+0x4C]
        c.edx = R32(c.edi);  // 00329C1F mov edx, [edi]
        c.ebx = R32(c.eax);  // 00329C21 mov ebx, [eax]
        c.ecx = c.edi;  // 00329C23 mov ecx, edi
        CallAt(c, R32(c.edx + 0xCCu), 0x00329C2B);  // 00329C25 call [edx+0xCC]
        c.eax = R32(c.edi);  // 00329C2B mov eax, [edi]
        Push(c, c.ecx);  // 00329C2D push ecx
        c.ecx = c.edi;  // 00329C2E mov ecx, edi
        FstpF(c, c.esp);  // 00329C30 fstp [esp]
        CallAt(c, R32(c.eax + 0xC8u), 0x00329C39);  // 00329C33 call [eax+0xC8]
        Push(c, c.ecx);  // 00329C39 push ecx
        c.ecx = R32(c.esi + 0x4Cu);  // 00329C3A mov ecx, [esi+0x4C]
        FstpF(c, c.esp);  // 00329C3D fstp [esp]
        CallAt(c, R32(c.ebx + 0x7Cu), 0x00329C43);  // 00329C40 call [ebx+0x7C]
    }
    c.edi = Pop(c);  // 00329C43 pop edi
    c.ebx = Pop(c);  // 00329C44 pop ebx
    c.ecx = Pop(c);  // 00329C45 pop ecx
    return Ret(c);  // 00329C46 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00328720) { decomp::FE_SetupGameplayOptions(ctx); }
DECOMP_FUNC(00329480) { decomp::FE_SetupPauseOptions(ctx); }
