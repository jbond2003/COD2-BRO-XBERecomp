// ui / ui_menu, agent 1 round 94: the panels' set-up
// Drafted by tools/decomp/draft.py from the game's listing (each line keeps the instruction it comes
// from): the same registers, pushes, frames and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// FE_SetupPanel (0032A910): (eax the panel, edx its name, one argument) a loaded panel handed to its set-up function by its file name (propaganda_menu.panel and on), those not known left as they are
void FE_SetupPanel(X86Context& c) {
    bool f_32A929 = false, f_32A957 = false, f_32A981 = false, f_32A9D3 = false, f_32A9FD = false, f_32AA27 = false, f_32AA51 = false, f_32AA7C = false, f_32AAA3 = false, f_32AACD = false, f_32AAF7 = false, f_32AB21 = false, f_32AB4B = false, f_32AB75 = false, f_32ABA4 = false, f_32ABCE = false, f_32ABF8 = false, f_32AC21 = false, f_32AC4B = false, f_32AC75 = false, f_32AC9F = false, f_32ACC9 = false, f_32ACF3 = false, f_32AD1E = false, f_32AD48 = false, f_32AD72 = false, f_32AD9C = false, f_32ADC2 = false, f_32ADEC = false, f_32AE16 = false, f_32AE40 = false, f_32AE6A = false, f_32AE8F = false, f_32AEB5 = false, f_32AEDD = false, f_32A927 = false, f_32A955 = false, f_32A97F = false, f_32A9D1 = false, f_32A9FB = false, f_32AA25 = false, f_32AA4F = false, f_32AA7A = false, f_32AAA1 = false, f_32AACB = false, f_32AAF5 = false, f_32AB1F = false, f_32AB49 = false, f_32AB73 = false, f_32ABA2 = false, f_32ABCC = false, f_32ABF6 = false, f_32AC1F = false, f_32AC49 = false, f_32AC73 = false, f_32AC9D = false, f_32ACC7 = false, f_32ACF1 = false, f_32AD1C = false, f_32AD46 = false, f_32AD70 = false, f_32AD9A = false, f_32ADC0 = false, f_32ADEA = false, f_32AE14 = false, f_32AE3E = false, f_32AE68 = false, f_32AE8D = false, f_32AEB3 = false, f_32AEDB = false;
    uint32_t ua = 0;
    Push(c, c.ebx);  // 0032A910 push ebx
    Push(c, c.esi);  // 0032A911 push esi
    Push(c, c.edi);  // 0032A912 push edi
    c.ebx = 0u;  // 0032A913 xor ebx, ebx
    SetLow8(c.ebx, uint32_t(R8(0x95E7F8u)));  // 0032A915 mov bl, byte ptr [0x0095E7F8]
    c.edi = 0x82CF9Cu;  // 0032A91B mov edi, 0x82CF9C
    c.esi = c.edx;  // 0032A920 mov esi, edx
    c.ecx = 0x16u;  // 0032A922 mov ecx, 0x16
    { const uint32_t d = c.df ? 0xFFFFFFFFu : 1u; f_32A927 = true; while (c.ecx) { f_32A927 = R8(c.esi) == R8(c.edi); c.esi += d, c.edi += d, c.ecx--; if (!f_32A927) break; } }  // 0032A927 repe cmpsb
    f_32A929 = !f_32A927;  // 0032A927 repe cmpsb (the flags 0032A929 uses)
    if (f_32A929) goto loc_0032A946;  // 0032A929 jnz 0x0032A946
    if ((c.ebx & 0xFF) != 0) goto loc_0032A946;  // 0032A92D jnz 0x0032A946
    c.ecx = R32(0x95F8F8u);  // 0032A92F mov ecx, [0x0095F8F8]
    c.edx = R32(c.ecx + 0x4u);  // 0032A935 mov edx, [ecx+0x04]
    c.esi = R32(c.edx + 0x4u);  // 0032A938 mov esi, [edx+0x04]
    CallAt(c, 0x00328F70, 0x0032A940);  // 0032A93B call 0x00328F70
    c.edi = Pop(c);  // 0032A940 pop edi
    c.esi = Pop(c);  // 0032A941 pop esi
    c.ebx = Pop(c);  // 0032A942 pop ebx
    return Ret(c, 0x4);  // 0032A943 ret 0x04
loc_0032A946:
    Push(c, c.ebp);  // 0032A946 push ebp
    c.edi = 0x82CF78u;  // 0032A947 mov edi, 0x82CF78
    c.esi = c.edx;  // 0032A94C mov esi, edx
    c.ecx = 0x22u;  // 0032A94E mov ecx, 0x22
    c.ebp = 0u;  // 0032A953 xor ebp, ebp
    { const uint32_t d = c.df ? 0xFFFFFFFFu : 1u; f_32A955 = true; while (c.ecx) { f_32A955 = R8(c.esi) == R8(c.edi); c.esi += d, c.edi += d, c.ecx--; if (!f_32A955) break; } }  // 0032A955 repe cmpsb
    f_32A957 = !f_32A955;  // 0032A955 repe cmpsb (the flags 0032A957 uses)
    if (!(f_32A957)) {  // 0032A957 jnz 0x0032A971
        c.ecx = R32(0x95F8F8u);  // 0032A959 mov ecx, [0x0095F8F8]
        c.edx = R32(c.ecx + 0x4u);  // 0032A95F mov edx, [ecx+0x04]
        c.esi = R32(c.edx + 0x8u);  // 0032A962 mov esi, [edx+0x08]
        CallAt(c, 0x00328D10, 0x0032A96A);  // 0032A965 call 0x00328D10
        c.ebp = Pop(c);  // 0032A96A pop ebp
        c.edi = Pop(c);  // 0032A96B pop edi
        c.esi = Pop(c);  // 0032A96C pop esi
        c.ebx = Pop(c);  // 0032A96D pop ebx
        return Ret(c, 0x4);  // 0032A96E ret 0x04
    }
    c.edi = 0x82CF60u;  // 0032A971 mov edi, 0x82CF60
    c.esi = c.edx;  // 0032A976 mov esi, edx
    c.ecx = 0x17u;  // 0032A978 mov ecx, 0x17
    c.ebp = 0u;  // 0032A97D xor ebp, ebp
    { const uint32_t d = c.df ? 0xFFFFFFFFu : 1u; f_32A97F = true; while (c.ecx) { f_32A97F = R8(c.esi) == R8(c.edi); c.esi += d, c.edi += d, c.ecx--; if (!f_32A97F) break; } }  // 0032A97F repe cmpsb
    f_32A981 = !f_32A97F;  // 0032A97F repe cmpsb (the flags 0032A981 uses)
    if (!(f_32A981)) {  // 0032A981 jnz 0x0032A9C3
        ua = c.eax;
        c.ecx = R32(0x95F8F8u);  // 0032A985 mov ecx, [0x0095F8F8]
        c.edx = R32(c.ecx + 0x4u);  // 0032A98B mov edx, [ecx+0x04]
        c.esi = R32(c.edx);  // 0032A98E mov esi, [edx]
        W32(c.esi + 0x34u, c.eax);  // 0032A990 mov [esi+0x34], eax
        if (ua == 0) goto loc_0032AF04;  // 0032A993 jz 0x0032AF04
        Push(c, 0x2u);  // 0032A999 push 0x02
        c.edi = c.eax;  // 0032A99B mov edi, eax
        CallAt(c, 0x00310070, 0x0032A9A2);  // 0032A99D call 0x00310070
        c.eax = R32(c.esi + 0x34u);  // 0032A9A2 mov eax, [esi+0x34]
        Push(c, c.eax);  // 0032A9A5 push eax
        c.ebx = 0x82CBD0u;  // 0032A9A6 mov ebx, 0x82CBD0
        CallAt(c, 0x003215C0, 0x0032A9B0);  // 0032A9AB call 0x003215C0
        c.edx = R32(c.eax);  // 0032A9B0 mov edx, [eax]
        c.ebp = Pop(c);  // 0032A9B2 pop ebp
        c.edi = Pop(c);  // 0032A9B3 pop edi
        c.esi = Pop(c);  // 0032A9B4 pop esi
        c.ebx = Pop(c);  // 0032A9B5 pop ebx
        W32(c.esp + 0x4u, 0x82CBB0u);  // 0032A9B6 mov dword ptr [esp+0x04], 0x82CBB0
        c.ecx = c.eax;  // 0032A9BE mov ecx, eax
        return Jump(c, R32(c.edx + 0x6Cu));  // 0032A9C0 jmp [edx+0x6C]
    }
    c.edi = 0x82CF44u;  // 0032A9C3 mov edi, 0x82CF44
    c.esi = c.edx;  // 0032A9C8 mov esi, edx
    c.ecx = 0x19u;  // 0032A9CA mov ecx, 0x19
    c.ebp = 0u;  // 0032A9CF xor ebp, ebp
    { const uint32_t d = c.df ? 0xFFFFFFFFu : 1u; f_32A9D1 = true; while (c.ecx) { f_32A9D1 = R8(c.esi) == R8(c.edi); c.esi += d, c.edi += d, c.ecx--; if (!f_32A9D1) break; } }  // 0032A9D1 repe cmpsb
    f_32A9D3 = !f_32A9D1;  // 0032A9D1 repe cmpsb (the flags 0032A9D3 uses)
    if (!(f_32A9D3)) {  // 0032A9D3 jnz 0x0032A9ED
        c.ecx = R32(0x95F8F8u);  // 0032A9D5 mov ecx, [0x0095F8F8]
        c.edx = R32(c.ecx + 0x4u);  // 0032A9DB mov edx, [ecx+0x04]
        c.esi = R32(c.edx + 0x3Cu);  // 0032A9DE mov esi, [edx+0x3C]
        CallAt(c, 0x003256B0, 0x0032A9E6);  // 0032A9E1 call 0x003256B0
        c.ebp = Pop(c);  // 0032A9E6 pop ebp
        c.edi = Pop(c);  // 0032A9E7 pop edi
        c.esi = Pop(c);  // 0032A9E8 pop esi
        c.ebx = Pop(c);  // 0032A9E9 pop ebx
        return Ret(c, 0x4);  // 0032A9EA ret 0x04
    }
    c.edi = 0x82CF2Cu;  // 0032A9ED mov edi, 0x82CF2C
    c.esi = c.edx;  // 0032A9F2 mov esi, edx
    c.ecx = 0x16u;  // 0032A9F4 mov ecx, 0x16
    c.ebp = 0u;  // 0032A9F9 xor ebp, ebp
    { const uint32_t d = c.df ? 0xFFFFFFFFu : 1u; f_32A9FB = true; while (c.ecx) { f_32A9FB = R8(c.esi) == R8(c.edi); c.esi += d, c.edi += d, c.ecx--; if (!f_32A9FB) break; } }  // 0032A9FB repe cmpsb
    f_32A9FD = !f_32A9FB;  // 0032A9FB repe cmpsb (the flags 0032A9FD uses)
    if (!(f_32A9FD)) {  // 0032A9FD jnz 0x0032AA17
        c.ecx = R32(0x95F8F8u);  // 0032A9FF mov ecx, [0x0095F8F8]
        c.edx = R32(c.ecx + 0x4u);  // 0032AA05 mov edx, [ecx+0x04]
        c.esi = R32(c.edx + 0x34u);  // 0032AA08 mov esi, [edx+0x34]
        CallAt(c, 0x00325E60, 0x0032AA10);  // 0032AA0B call 0x00325E60
        c.ebp = Pop(c);  // 0032AA10 pop ebp
        c.edi = Pop(c);  // 0032AA11 pop edi
        c.esi = Pop(c);  // 0032AA12 pop esi
        c.ebx = Pop(c);  // 0032AA13 pop ebx
        return Ret(c, 0x4);  // 0032AA14 ret 0x04
    }
    c.edi = 0x82CF0Cu;  // 0032AA17 mov edi, 0x82CF0C
    c.esi = c.edx;  // 0032AA1C mov esi, edx
    c.ecx = 0x1Du;  // 0032AA1E mov ecx, 0x1D
    c.ebp = 0u;  // 0032AA23 xor ebp, ebp
    { const uint32_t d = c.df ? 0xFFFFFFFFu : 1u; f_32AA25 = true; while (c.ecx) { f_32AA25 = R8(c.esi) == R8(c.edi); c.esi += d, c.edi += d, c.ecx--; if (!f_32AA25) break; } }  // 0032AA25 repe cmpsb
    f_32AA27 = !f_32AA25;  // 0032AA25 repe cmpsb (the flags 0032AA27 uses)
    if (!(f_32AA27)) {  // 0032AA27 jnz 0x0032AA41
        c.ecx = R32(0x95F8F8u);  // 0032AA29 mov ecx, [0x0095F8F8]
        c.edx = R32(c.ecx + 0x4u);  // 0032AA2F mov edx, [ecx+0x04]
        c.ecx = R32(c.edx + 0xCu);  // 0032AA32 mov ecx, [edx+0x0C]
        CallAt(c, 0x00328AF0, 0x0032AA3A);  // 0032AA35 call 0x00328AF0
        c.ebp = Pop(c);  // 0032AA3A pop ebp
        c.edi = Pop(c);  // 0032AA3B pop edi
        c.esi = Pop(c);  // 0032AA3C pop esi
        c.ebx = Pop(c);  // 0032AA3D pop ebx
        return Ret(c, 0x4);  // 0032AA3E ret 0x04
    }
    c.edi = 0x82CEF0u;  // 0032AA41 mov edi, 0x82CEF0
    c.esi = c.edx;  // 0032AA46 mov esi, edx
    c.ecx = 0x19u;  // 0032AA48 mov ecx, 0x19
    c.ebp = 0u;  // 0032AA4D xor ebp, ebp
    { const uint32_t d = c.df ? 0xFFFFFFFFu : 1u; f_32AA4F = true; while (c.ecx) { f_32AA4F = R8(c.esi) == R8(c.edi); c.esi += d, c.edi += d, c.ecx--; if (!f_32AA4F) break; } }  // 0032AA4F repe cmpsb
    f_32AA51 = !f_32AA4F;  // 0032AA4F repe cmpsb (the flags 0032AA51 uses)
    if (!(f_32AA51)) {  // 0032AA51 jnz 0x0032AA6C
        c.ecx = R32(0x95F8F8u);  // 0032AA53 mov ecx, [0x0095F8F8]
        c.edx = R32(c.ecx + 0x4u);  // 0032AA59 mov edx, [ecx+0x04]
        c.ecx = R32(c.edx + 0x44u);  // 0032AA5C mov ecx, [edx+0x44]
        c.ebp = Pop(c);  // 0032AA5F pop ebp
        c.edi = Pop(c);  // 0032AA60 pop edi
        c.esi = Pop(c);  // 0032AA61 pop esi
        c.ebx = Pop(c);  // 0032AA62 pop ebx
        W32(c.esp + 0x4u, c.ecx);  // 0032AA63 mov [esp+0x04], ecx
        return Jump(c, 0x00324F70);  // 0032AA67 jmp 0x00324F70
    }
    c.edi = 0x82CED8u;  // 0032AA6C mov edi, 0x82CED8
    c.esi = c.edx;  // 0032AA71 mov esi, edx
    c.ecx = 0x16u;  // 0032AA73 mov ecx, 0x16
    c.ebp = 0u;  // 0032AA78 xor ebp, ebp
    { const uint32_t d = c.df ? 0xFFFFFFFFu : 1u; f_32AA7A = true; while (c.ecx) { f_32AA7A = R8(c.esi) == R8(c.edi); c.esi += d, c.edi += d, c.ecx--; if (!f_32AA7A) break; } }  // 0032AA7A repe cmpsb
    f_32AA7C = !f_32AA7A;  // 0032AA7A repe cmpsb (the flags 0032AA7C uses)
    if (!(f_32AA7C)) {  // 0032AA7C jnz 0x0032AA93
        c.edx = R32(0x95F900u);  // 0032AA7E mov edx, [0x0095F900]
        c.esi = R32(c.edx + 0x1Cu);  // 0032AA84 mov esi, [edx+0x1C]
        CallAt(c, 0x00329FE0, 0x0032AA8C);  // 0032AA87 call 0x00329FE0
        c.ebp = Pop(c);  // 0032AA8C pop ebp
        c.edi = Pop(c);  // 0032AA8D pop edi
        c.esi = Pop(c);  // 0032AA8E pop esi
        c.ebx = Pop(c);  // 0032AA8F pop ebx
        return Ret(c, 0x4);  // 0032AA90 ret 0x04
    }
    c.edi = 0x82CEBCu;  // 0032AA93 mov edi, 0x82CEBC
    c.esi = c.edx;  // 0032AA98 mov esi, edx
    c.ecx = 0x1Au;  // 0032AA9A mov ecx, 0x1A
    c.ebp = 0u;  // 0032AA9F xor ebp, ebp
    { const uint32_t d = c.df ? 0xFFFFFFFFu : 1u; f_32AAA1 = true; while (c.ecx) { f_32AAA1 = R8(c.esi) == R8(c.edi); c.esi += d, c.edi += d, c.ecx--; if (!f_32AAA1) break; } }  // 0032AAA1 repe cmpsb
    f_32AAA3 = !f_32AAA1;  // 0032AAA1 repe cmpsb (the flags 0032AAA3 uses)
    if (!(f_32AAA3)) {  // 0032AAA3 jnz 0x0032AABD
        c.ecx = R32(0x95F8F8u);  // 0032AAA5 mov ecx, [0x0095F8F8]
        c.edx = R32(c.ecx + 0x4u);  // 0032AAAB mov edx, [ecx+0x04]
        c.esi = R32(c.edx + 0x20u);  // 0032AAAE mov esi, [edx+0x20]
        CallAt(c, 0x00327490, 0x0032AAB6);  // 0032AAB1 call 0x00327490
        c.ebp = Pop(c);  // 0032AAB6 pop ebp
        c.edi = Pop(c);  // 0032AAB7 pop edi
        c.esi = Pop(c);  // 0032AAB8 pop esi
        c.ebx = Pop(c);  // 0032AAB9 pop ebx
        return Ret(c, 0x4);  // 0032AABA ret 0x04
    }
    c.edi = 0x82CE9Cu;  // 0032AABD mov edi, 0x82CE9C
    c.esi = c.edx;  // 0032AAC2 mov esi, edx
    c.ecx = 0x20u;  // 0032AAC4 mov ecx, 0x20
    c.ebp = 0u;  // 0032AAC9 xor ebp, ebp
    { const uint32_t d = c.df ? 0xFFFFFFFFu : 1u; f_32AACB = true; while (c.ecx) { f_32AACB = R8(c.esi) == R8(c.edi); c.esi += d, c.edi += d, c.ecx--; if (!f_32AACB) break; } }  // 0032AACB repe cmpsb
    f_32AACD = !f_32AACB;  // 0032AACB repe cmpsb (the flags 0032AACD uses)
    if (!(f_32AACD)) {  // 0032AACD jnz 0x0032AAE7
        c.ecx = R32(0x95F8F8u);  // 0032AACF mov ecx, [0x0095F8F8]
        c.edx = R32(c.ecx + 0x4u);  // 0032AAD5 mov edx, [ecx+0x04]
        c.esi = R32(c.edx + 0x24u);  // 0032AAD8 mov esi, [edx+0x24]
        CallAt(c, 0x00326F20, 0x0032AAE0);  // 0032AADB call 0x00326F20
        c.ebp = Pop(c);  // 0032AAE0 pop ebp
        c.edi = Pop(c);  // 0032AAE1 pop edi
        c.esi = Pop(c);  // 0032AAE2 pop esi
        c.ebx = Pop(c);  // 0032AAE3 pop ebx
        return Ret(c, 0x4);  // 0032AAE4 ret 0x04
    }
    c.edi = 0x82CE7Cu;  // 0032AAE7 mov edi, 0x82CE7C
    c.esi = c.edx;  // 0032AAEC mov esi, edx
    c.ecx = 0x1Du;  // 0032AAEE mov ecx, 0x1D
    c.ebp = 0u;  // 0032AAF3 xor ebp, ebp
    { const uint32_t d = c.df ? 0xFFFFFFFFu : 1u; f_32AAF5 = true; while (c.ecx) { f_32AAF5 = R8(c.esi) == R8(c.edi); c.esi += d, c.edi += d, c.ecx--; if (!f_32AAF5) break; } }  // 0032AAF5 repe cmpsb
    f_32AAF7 = !f_32AAF5;  // 0032AAF5 repe cmpsb (the flags 0032AAF7 uses)
    if (!(f_32AAF7)) {  // 0032AAF7 jnz 0x0032AB11
        c.ecx = R32(0x95F8F8u);  // 0032AAF9 mov ecx, [0x0095F8F8]
        c.edx = R32(c.ecx + 0x4u);  // 0032AAFF mov edx, [ecx+0x04]
        c.ecx = R32(c.edx + 0x28u);  // 0032AB02 mov ecx, [edx+0x28]
        CallAt(c, 0x00326970, 0x0032AB0A);  // 0032AB05 call 0x00326970
        c.ebp = Pop(c);  // 0032AB0A pop ebp
        c.edi = Pop(c);  // 0032AB0B pop edi
        c.esi = Pop(c);  // 0032AB0C pop esi
        c.ebx = Pop(c);  // 0032AB0D pop ebx
        return Ret(c, 0x4);  // 0032AB0E ret 0x04
    }
    c.edi = 0x82CE5Cu;  // 0032AB11 mov edi, 0x82CE5C
    c.esi = c.edx;  // 0032AB16 mov esi, edx
    c.ecx = 0x1Eu;  // 0032AB18 mov ecx, 0x1E
    c.ebp = 0u;  // 0032AB1D xor ebp, ebp
    { const uint32_t d = c.df ? 0xFFFFFFFFu : 1u; f_32AB1F = true; while (c.ecx) { f_32AB1F = R8(c.esi) == R8(c.edi); c.esi += d, c.edi += d, c.ecx--; if (!f_32AB1F) break; } }  // 0032AB1F repe cmpsb
    f_32AB21 = !f_32AB1F;  // 0032AB1F repe cmpsb (the flags 0032AB21 uses)
    if (!(f_32AB21)) {  // 0032AB21 jnz 0x0032AB3B
        c.ecx = R32(0x95F8F8u);  // 0032AB23 mov ecx, [0x0095F8F8]
        c.edx = R32(c.ecx + 0x4u);  // 0032AB29 mov edx, [ecx+0x04]
        c.ecx = R32(c.edx + 0x2Cu);  // 0032AB2C mov ecx, [edx+0x2C]
        CallAt(c, 0x00326460, 0x0032AB34);  // 0032AB2F call 0x00326460
        c.ebp = Pop(c);  // 0032AB34 pop ebp
        c.edi = Pop(c);  // 0032AB35 pop edi
        c.esi = Pop(c);  // 0032AB36 pop esi
        c.ebx = Pop(c);  // 0032AB37 pop ebx
        return Ret(c, 0x4);  // 0032AB38 ret 0x04
    }
    c.edi = 0x82CE3Cu;  // 0032AB3B mov edi, 0x82CE3C
    c.esi = c.edx;  // 0032AB40 mov esi, edx
    c.ecx = 0x1Eu;  // 0032AB42 mov ecx, 0x1E
    c.ebp = 0u;  // 0032AB47 xor ebp, ebp
    { const uint32_t d = c.df ? 0xFFFFFFFFu : 1u; f_32AB49 = true; while (c.ecx) { f_32AB49 = R8(c.esi) == R8(c.edi); c.esi += d, c.edi += d, c.ecx--; if (!f_32AB49) break; } }  // 0032AB49 repe cmpsb
    f_32AB4B = !f_32AB49;  // 0032AB49 repe cmpsb (the flags 0032AB4B uses)
    if (!(f_32AB4B)) {  // 0032AB4B jnz 0x0032AB65
        c.ecx = R32(0x95F8F8u);  // 0032AB4D mov ecx, [0x0095F8F8]
        c.edx = R32(c.ecx + 0x4u);  // 0032AB53 mov edx, [ecx+0x04]
        c.ecx = R32(c.edx + 0x30u);  // 0032AB56 mov ecx, [edx+0x30]
        CallAt(c, 0x00326010, 0x0032AB5E);  // 0032AB59 call 0x00326010
        c.ebp = Pop(c);  // 0032AB5E pop ebp
        c.edi = Pop(c);  // 0032AB5F pop edi
        c.esi = Pop(c);  // 0032AB60 pop esi
        c.ebx = Pop(c);  // 0032AB61 pop ebx
        return Ret(c, 0x4);  // 0032AB62 ret 0x04
    }
    c.edi = 0x82CE1Cu;  // 0032AB65 mov edi, 0x82CE1C
    c.esi = c.edx;  // 0032AB6A mov esi, edx
    c.ecx = 0x1Eu;  // 0032AB6C mov ecx, 0x1E
    c.ebp = 0u;  // 0032AB71 xor ebp, ebp
    { const uint32_t d = c.df ? 0xFFFFFFFFu : 1u; f_32AB73 = true; while (c.ecx) { f_32AB73 = R8(c.esi) == R8(c.edi); c.esi += d, c.edi += d, c.ecx--; if (!f_32AB73) break; } }  // 0032AB73 repe cmpsb
    f_32AB75 = !f_32AB73;  // 0032AB73 repe cmpsb (the flags 0032AB75 uses)
    if (f_32AB75) goto loc_0032AB94;  // 0032AB75 jnz 0x0032AB94
    if ((c.ebx & 0xFF) != 0x1u) goto loc_0032AB94;  // 0032AB7A jnz 0x0032AB94
    c.ecx = R32(0x95F8F8u);  // 0032AB7C mov ecx, [0x0095F8F8]
    c.edx = R32(c.ecx + 0x4u);  // 0032AB82 mov edx, [ecx+0x04]
    c.esi = R32(c.edx + 0x4u);  // 0032AB85 mov esi, [edx+0x04]
    CallAt(c, 0x00328F70, 0x0032AB8D);  // 0032AB88 call 0x00328F70
    c.ebp = Pop(c);  // 0032AB8D pop ebp
    c.edi = Pop(c);  // 0032AB8E pop edi
    c.esi = Pop(c);  // 0032AB8F pop esi
    c.ebx = Pop(c);  // 0032AB90 pop ebx
    return Ret(c, 0x4);  // 0032AB91 ret 0x04
loc_0032AB94:
    c.edi = 0x82CE00u;  // 0032AB94 mov edi, 0x82CE00
    c.esi = c.edx;  // 0032AB99 mov esi, edx
    c.ecx = 0x1Au;  // 0032AB9B mov ecx, 0x1A
    c.ebx = 0u;  // 0032ABA0 xor ebx, ebx
    { const uint32_t d = c.df ? 0xFFFFFFFFu : 1u; f_32ABA2 = true; while (c.ecx) { f_32ABA2 = R8(c.esi) == R8(c.edi); c.esi += d, c.edi += d, c.ecx--; if (!f_32ABA2) break; } }  // 0032ABA2 repe cmpsb
    f_32ABA4 = !f_32ABA2;  // 0032ABA2 repe cmpsb (the flags 0032ABA4 uses)
    if (!(f_32ABA4)) {  // 0032ABA4 jnz 0x0032ABBE
        c.ecx = R32(0x95F8F8u);  // 0032ABA6 mov ecx, [0x0095F8F8]
        c.edx = R32(c.ecx + 0x4u);  // 0032ABAC mov edx, [ecx+0x04]
        c.esi = R32(c.edx + 0x4Cu);  // 0032ABAF mov esi, [edx+0x4C]
        CallAt(c, 0x00324740, 0x0032ABB7);  // 0032ABB2 call 0x00324740
        c.ebp = Pop(c);  // 0032ABB7 pop ebp
        c.edi = Pop(c);  // 0032ABB8 pop edi
        c.esi = Pop(c);  // 0032ABB9 pop esi
        c.ebx = Pop(c);  // 0032ABBA pop ebx
        return Ret(c, 0x4);  // 0032ABBB ret 0x04
    }
    c.edi = 0x82CDE4u;  // 0032ABBE mov edi, 0x82CDE4
    c.esi = c.edx;  // 0032ABC3 mov esi, edx
    c.ecx = 0x1Cu;  // 0032ABC5 mov ecx, 0x1C
    c.ebx = 0u;  // 0032ABCA xor ebx, ebx
    { const uint32_t d = c.df ? 0xFFFFFFFFu : 1u; f_32ABCC = true; while (c.ecx) { f_32ABCC = R8(c.esi) == R8(c.edi); c.esi += d, c.edi += d, c.ecx--; if (!f_32ABCC) break; } }  // 0032ABCC repe cmpsb
    f_32ABCE = !f_32ABCC;  // 0032ABCC repe cmpsb (the flags 0032ABCE uses)
    if (!(f_32ABCE)) {  // 0032ABCE jnz 0x0032ABE8
        c.ecx = R32(0x95F8F8u);  // 0032ABD0 mov ecx, [0x0095F8F8]
        c.edx = R32(c.ecx + 0x4u);  // 0032ABD6 mov edx, [ecx+0x04]
        c.esi = R32(c.edx + 0x48u);  // 0032ABD9 mov esi, [edx+0x48]
        CallAt(c, 0x00324AB0, 0x0032ABE1);  // 0032ABDC call 0x00324AB0
        c.ebp = Pop(c);  // 0032ABE1 pop ebp
        c.edi = Pop(c);  // 0032ABE2 pop edi
        c.esi = Pop(c);  // 0032ABE3 pop esi
        c.ebx = Pop(c);  // 0032ABE4 pop ebx
        return Ret(c, 0x4);  // 0032ABE5 ret 0x04
    }
    c.edi = 0x82CDD0u;  // 0032ABE8 mov edi, 0x82CDD0
    c.esi = c.edx;  // 0032ABED mov esi, edx
    c.ecx = 0x11u;  // 0032ABEF mov ecx, 0x11
    c.ebx = 0u;  // 0032ABF4 xor ebx, ebx
    { const uint32_t d = c.df ? 0xFFFFFFFFu : 1u; f_32ABF6 = true; while (c.ecx) { f_32ABF6 = R8(c.esi) == R8(c.edi); c.esi += d, c.edi += d, c.ecx--; if (!f_32ABF6) break; } }  // 0032ABF6 repe cmpsb
    f_32ABF8 = !f_32ABF6;  // 0032ABF6 repe cmpsb (the flags 0032ABF8 uses)
    if (!(f_32ABF8)) {  // 0032ABF8 jnz 0x0032AC11
        c.ecx = R32(0x95F8FCu);  // 0032ABFA mov ecx, [0x0095F8FC]
        c.edx = R32(c.ecx + 0x4u);  // 0032AC00 mov edx, [ecx+0x04]
        c.esi = R32(c.edx);  // 0032AC03 mov esi, [edx]
        CallAt(c, 0x00329C80, 0x0032AC0A);  // 0032AC05 call 0x00329C80
        c.ebp = Pop(c);  // 0032AC0A pop ebp
        c.edi = Pop(c);  // 0032AC0B pop edi
        c.esi = Pop(c);  // 0032AC0C pop esi
        c.ebx = Pop(c);  // 0032AC0D pop ebx
        return Ret(c, 0x4);  // 0032AC0E ret 0x04
    }
    c.edi = 0x82CDB4u;  // 0032AC11 mov edi, 0x82CDB4
    c.esi = c.edx;  // 0032AC16 mov esi, edx
    c.ecx = 0x1Cu;  // 0032AC18 mov ecx, 0x1C
    c.ebx = 0u;  // 0032AC1D xor ebx, ebx
    { const uint32_t d = c.df ? 0xFFFFFFFFu : 1u; f_32AC1F = true; while (c.ecx) { f_32AC1F = R8(c.esi) == R8(c.edi); c.esi += d, c.edi += d, c.ecx--; if (!f_32AC1F) break; } }  // 0032AC1F repe cmpsb
    f_32AC21 = !f_32AC1F;  // 0032AC1F repe cmpsb (the flags 0032AC21 uses)
    if (!(f_32AC21)) {  // 0032AC21 jnz 0x0032AC3B
        c.ecx = R32(0x95F8FCu);  // 0032AC23 mov ecx, [0x0095F8FC]
        c.edx = R32(c.ecx + 0x4u);  // 0032AC29 mov edx, [ecx+0x04]
        c.esi = R32(c.edx + 0x4u);  // 0032AC2C mov esi, [edx+0x04]
        CallAt(c, 0x00329480, 0x0032AC34);  // 0032AC2F call 0x00329480
        c.ebp = Pop(c);  // 0032AC34 pop ebp
        c.edi = Pop(c);  // 0032AC35 pop edi
        c.esi = Pop(c);  // 0032AC36 pop esi
        c.ebx = Pop(c);  // 0032AC37 pop ebx
        return Ret(c, 0x4);  // 0032AC38 ret 0x04
    }
    c.edi = 0x82CDA0u;  // 0032AC3B mov edi, 0x82CDA0
    c.esi = c.edx;  // 0032AC40 mov esi, edx
    c.ecx = 0x13u;  // 0032AC42 mov ecx, 0x13
    c.ebx = 0u;  // 0032AC47 xor ebx, ebx
    { const uint32_t d = c.df ? 0xFFFFFFFFu : 1u; f_32AC49 = true; while (c.ecx) { f_32AC49 = R8(c.esi) == R8(c.edi); c.esi += d, c.edi += d, c.ecx--; if (!f_32AC49) break; } }  // 0032AC49 repe cmpsb
    f_32AC4B = !f_32AC49;  // 0032AC49 repe cmpsb (the flags 0032AC4B uses)
    if (!(f_32AC4B)) {  // 0032AC4B jnz 0x0032AC65
        c.ecx = R32(0x95F8FCu);  // 0032AC4D mov ecx, [0x0095F8FC]
        c.edx = R32(c.ecx + 0x4u);  // 0032AC53 mov edx, [ecx+0x04]
        c.esi = R32(c.edx + 0x8u);  // 0032AC56 mov esi, [edx+0x08]
        CallAt(c, 0x00327C70, 0x0032AC5E);  // 0032AC59 call 0x00327C70
        c.ebp = Pop(c);  // 0032AC5E pop ebp
        c.edi = Pop(c);  // 0032AC5F pop edi
        c.esi = Pop(c);  // 0032AC60 pop esi
        c.ebx = Pop(c);  // 0032AC61 pop ebx
        return Ret(c, 0x4);  // 0032AC62 ret 0x04
    }
    c.edi = 0x82CD88u;  // 0032AC65 mov edi, 0x82CD88
    c.esi = c.edx;  // 0032AC6A mov esi, edx
    c.ecx = 0x16u;  // 0032AC6C mov ecx, 0x16
    c.ebx = 0u;  // 0032AC71 xor ebx, ebx
    { const uint32_t d = c.df ? 0xFFFFFFFFu : 1u; f_32AC73 = true; while (c.ecx) { f_32AC73 = R8(c.esi) == R8(c.edi); c.esi += d, c.edi += d, c.ecx--; if (!f_32AC73) break; } }  // 0032AC73 repe cmpsb
    f_32AC75 = !f_32AC73;  // 0032AC73 repe cmpsb (the flags 0032AC75 uses)
    if (!(f_32AC75)) {  // 0032AC75 jnz 0x0032AC8F
        c.ecx = R32(0x95F8FCu);  // 0032AC77 mov ecx, [0x0095F8FC]
        c.edx = R32(c.ecx + 0x4u);  // 0032AC7D mov edx, [ecx+0x04]
        c.esi = R32(c.edx + 0x10u);  // 0032AC80 mov esi, [edx+0x10]
        CallAt(c, 0x003279B0, 0x0032AC88);  // 0032AC83 call 0x003279B0
        c.ebp = Pop(c);  // 0032AC88 pop ebp
        c.edi = Pop(c);  // 0032AC89 pop edi
        c.esi = Pop(c);  // 0032AC8A pop esi
        c.ebx = Pop(c);  // 0032AC8B pop ebx
        return Ret(c, 0x4);  // 0032AC8C ret 0x04
    }
    c.edi = 0x82CD70u;  // 0032AC8F mov edi, 0x82CD70
    c.esi = c.edx;  // 0032AC94 mov esi, edx
    c.ecx = 0x18u;  // 0032AC96 mov ecx, 0x18
    c.ebx = 0u;  // 0032AC9B xor ebx, ebx
    { const uint32_t d = c.df ? 0xFFFFFFFFu : 1u; f_32AC9D = true; while (c.ecx) { f_32AC9D = R8(c.esi) == R8(c.edi); c.esi += d, c.edi += d, c.ecx--; if (!f_32AC9D) break; } }  // 0032AC9D repe cmpsb
    f_32AC9F = !f_32AC9D;  // 0032AC9D repe cmpsb (the flags 0032AC9F uses)
    if (!(f_32AC9F)) {  // 0032AC9F jnz 0x0032ACB9
        c.ecx = R32(0x95F8FCu);  // 0032ACA1 mov ecx, [0x0095F8FC]
        c.edx = R32(c.ecx + 0x4u);  // 0032ACA7 mov edx, [ecx+0x04]
        c.esi = R32(c.edx + 0x14u);  // 0032ACAA mov esi, [edx+0x14]
        CallAt(c, 0x003278B0, 0x0032ACB2);  // 0032ACAD call 0x003278B0
        c.ebp = Pop(c);  // 0032ACB2 pop ebp
        c.edi = Pop(c);  // 0032ACB3 pop edi
        c.esi = Pop(c);  // 0032ACB4 pop esi
        c.ebx = Pop(c);  // 0032ACB5 pop ebx
        return Ret(c, 0x4);  // 0032ACB6 ret 0x04
    }
    c.edi = 0x82CD58u;  // 0032ACB9 mov edi, 0x82CD58
    c.esi = c.edx;  // 0032ACBE mov esi, edx
    c.ecx = 0x16u;  // 0032ACC0 mov ecx, 0x16
    c.ebx = 0u;  // 0032ACC5 xor ebx, ebx
    { const uint32_t d = c.df ? 0xFFFFFFFFu : 1u; f_32ACC7 = true; while (c.ecx) { f_32ACC7 = R8(c.esi) == R8(c.edi); c.esi += d, c.edi += d, c.ecx--; if (!f_32ACC7) break; } }  // 0032ACC7 repe cmpsb
    f_32ACC9 = !f_32ACC7;  // 0032ACC7 repe cmpsb (the flags 0032ACC9 uses)
    if (!(f_32ACC9)) {  // 0032ACC9 jnz 0x0032ACE3
        c.ecx = R32(0x95F8FCu);  // 0032ACCB mov ecx, [0x0095F8FC]
        c.edx = R32(c.ecx + 0x4u);  // 0032ACD1 mov edx, [ecx+0x04]
        c.esi = R32(c.edx + 0xCu);  // 0032ACD4 mov esi, [edx+0x0C]
        CallAt(c, 0x00327B00, 0x0032ACDC);  // 0032ACD7 call 0x00327B00
        c.ebp = Pop(c);  // 0032ACDC pop ebp
        c.edi = Pop(c);  // 0032ACDD pop edi
        c.esi = Pop(c);  // 0032ACDE pop esi
        c.ebx = Pop(c);  // 0032ACDF pop ebx
        return Ret(c, 0x4);  // 0032ACE0 ret 0x04
    }
    c.edi = 0x82CD38u;  // 0032ACE3 mov edi, 0x82CD38
    c.esi = c.edx;  // 0032ACE8 mov esi, edx
    c.ecx = 0x1Eu;  // 0032ACEA mov ecx, 0x1E
    c.ebx = 0u;  // 0032ACEF xor ebx, ebx
    { const uint32_t d = c.df ? 0xFFFFFFFFu : 1u; f_32ACF1 = true; while (c.ecx) { f_32ACF1 = R8(c.esi) == R8(c.edi); c.esi += d, c.edi += d, c.ecx--; if (!f_32ACF1) break; } }  // 0032ACF1 repe cmpsb
    f_32ACF3 = !f_32ACF1;  // 0032ACF1 repe cmpsb (the flags 0032ACF3 uses)
    if (!(f_32ACF3)) {  // 0032ACF3 jnz 0x0032AD0E
        c.ecx = R32(0x95F8FCu);  // 0032ACF5 mov ecx, [0x0095F8FC]
        c.edx = R32(c.ecx + 0x4u);  // 0032ACFB mov edx, [ecx+0x04]
        c.ecx = R32(c.edx + 0x18u);  // 0032ACFE mov ecx, [edx+0x18]
        c.ebp = Pop(c);  // 0032AD01 pop ebp
        c.edi = Pop(c);  // 0032AD02 pop edi
        c.esi = Pop(c);  // 0032AD03 pop esi
        c.ebx = Pop(c);  // 0032AD04 pop ebx
        W32(c.esp + 0x4u, c.ecx);  // 0032AD05 mov [esp+0x04], ecx
        return Jump(c, 0x00325370);  // 0032AD09 jmp 0x00325370
    }
    c.edi = 0x82CD24u;  // 0032AD0E mov edi, 0x82CD24
    c.esi = c.edx;  // 0032AD13 mov esi, edx
    c.ecx = 0x14u;  // 0032AD15 mov ecx, 0x14
    c.ebx = 0u;  // 0032AD1A xor ebx, ebx
    { const uint32_t d = c.df ? 0xFFFFFFFFu : 1u; f_32AD1C = true; while (c.ecx) { f_32AD1C = R8(c.esi) == R8(c.edi); c.esi += d, c.edi += d, c.ecx--; if (!f_32AD1C) break; } }  // 0032AD1C repe cmpsb
    f_32AD1E = !f_32AD1C;  // 0032AD1C repe cmpsb (the flags 0032AD1E uses)
    if (!(f_32AD1E)) {  // 0032AD1E jnz 0x0032AD38
        c.edx = R32(0x95F8FCu);  // 0032AD20 mov edx, [0x0095F8FC]
        c.ecx = R32(c.edx + 0x4u);  // 0032AD26 mov ecx, [edx+0x04]
        c.esi = R32(c.ecx + 0x1Cu);  // 0032AD29 mov esi, [ecx+0x1C]
        CallAt(c, 0x00325210, 0x0032AD31);  // 0032AD2C call 0x00325210
        c.ebp = Pop(c);  // 0032AD31 pop ebp
        c.edi = Pop(c);  // 0032AD32 pop edi
        c.esi = Pop(c);  // 0032AD33 pop esi
        c.ebx = Pop(c);  // 0032AD34 pop ebx
        return Ret(c, 0x4);  // 0032AD35 ret 0x04
    }
    c.edi = 0x82CD10u;  // 0032AD38 mov edi, 0x82CD10
    c.esi = c.edx;  // 0032AD3D mov esi, edx
    c.ecx = 0x14u;  // 0032AD3F mov ecx, 0x14
    c.ebx = 0u;  // 0032AD44 xor ebx, ebx
    { const uint32_t d = c.df ? 0xFFFFFFFFu : 1u; f_32AD46 = true; while (c.ecx) { f_32AD46 = R8(c.esi) == R8(c.edi); c.esi += d, c.edi += d, c.ecx--; if (!f_32AD46) break; } }  // 0032AD46 repe cmpsb
    f_32AD48 = !f_32AD46;  // 0032AD46 repe cmpsb (the flags 0032AD48 uses)
    if (!(f_32AD48)) {  // 0032AD48 jnz 0x0032AD62
        c.edx = R32(0x95F8F8u);  // 0032AD4A mov edx, [0x0095F8F8]
        c.ecx = R32(c.edx + 0x4u);  // 0032AD50 mov ecx, [edx+0x04]
        c.esi = R32(c.ecx + 0x10u);  // 0032AD53 mov esi, [ecx+0x10]
        CallAt(c, 0x00328720, 0x0032AD5B);  // 0032AD56 call 0x00328720
        c.ebp = Pop(c);  // 0032AD5B pop ebp
        c.edi = Pop(c);  // 0032AD5C pop edi
        c.esi = Pop(c);  // 0032AD5D pop esi
        c.ebx = Pop(c);  // 0032AD5E pop ebx
        return Ret(c, 0x4);  // 0032AD5F ret 0x04
    }
    c.edi = 0x82CCF0u;  // 0032AD62 mov edi, 0x82CCF0
    c.esi = c.edx;  // 0032AD67 mov esi, edx
    c.ecx = 0x20u;  // 0032AD69 mov ecx, 0x20
    c.ebx = 0u;  // 0032AD6E xor ebx, ebx
    { const uint32_t d = c.df ? 0xFFFFFFFFu : 1u; f_32AD70 = true; while (c.ecx) { f_32AD70 = R8(c.esi) == R8(c.edi); c.esi += d, c.edi += d, c.ecx--; if (!f_32AD70) break; } }  // 0032AD70 repe cmpsb
    f_32AD72 = !f_32AD70;  // 0032AD70 repe cmpsb (the flags 0032AD72 uses)
    if (!(f_32AD72)) {  // 0032AD72 jnz 0x0032AD8C
        c.edx = R32(0x95F8F8u);  // 0032AD74 mov edx, [0x0095F8F8]
        c.ecx = R32(c.edx + 0x4u);  // 0032AD7A mov ecx, [edx+0x04]
        c.esi = R32(c.ecx + 0x14u);  // 0032AD7D mov esi, [ecx+0x14]
        CallAt(c, 0x00328210, 0x0032AD85);  // 0032AD80 call 0x00328210
        c.ebp = Pop(c);  // 0032AD85 pop ebp
        c.edi = Pop(c);  // 0032AD86 pop edi
        c.esi = Pop(c);  // 0032AD87 pop esi
        c.ebx = Pop(c);  // 0032AD88 pop ebx
        return Ret(c, 0x4);  // 0032AD89 ret 0x04
    }
    c.edi = 0x82CCDCu;  // 0032AD8C mov edi, 0x82CCDC
    c.esi = c.edx;  // 0032AD91 mov esi, edx
    c.ecx = 0x13u;  // 0032AD93 mov ecx, 0x13
    c.ebx = 0u;  // 0032AD98 xor ebx, ebx
    { const uint32_t d = c.df ? 0xFFFFFFFFu : 1u; f_32AD9A = true; while (c.ecx) { f_32AD9A = R8(c.esi) == R8(c.edi); c.esi += d, c.edi += d, c.ecx--; if (!f_32AD9A) break; } }  // 0032AD9A repe cmpsb
    f_32AD9C = !f_32AD9A;  // 0032AD9A repe cmpsb (the flags 0032AD9C uses)
    if (!(f_32AD9C)) {  // 0032AD9C jnz 0x0032ADB2
        c.edx = R32(c.esp + 0x14u);  // 0032AD9E mov edx, [esp+0x14]
        c.ecx = R32(c.edx + 0x28u);  // 0032ADA2 mov ecx, [edx+0x28]
        c.ebp = Pop(c);  // 0032ADA5 pop ebp
        c.edi = Pop(c);  // 0032ADA6 pop edi
        c.esi = Pop(c);  // 0032ADA7 pop esi
        c.ebx = Pop(c);  // 0032ADA8 pop ebx
        W32(c.esp + 0x4u, c.ecx);  // 0032ADA9 mov [esp+0x04], ecx
        return Jump(c, 0x0032A660);  // 0032ADAD jmp 0x0032A660
    }
    c.edi = 0x82CCC4u;  // 0032ADB2 mov edi, 0x82CCC4
    c.esi = c.edx;  // 0032ADB7 mov esi, edx
    c.ecx = 0x17u;  // 0032ADB9 mov ecx, 0x17
    c.ebx = 0u;  // 0032ADBE xor ebx, ebx
    { const uint32_t d = c.df ? 0xFFFFFFFFu : 1u; f_32ADC0 = true; while (c.ecx) { f_32ADC0 = R8(c.esi) == R8(c.edi); c.esi += d, c.edi += d, c.ecx--; if (!f_32ADC0) break; } }  // 0032ADC0 repe cmpsb
    f_32ADC2 = !f_32ADC0;  // 0032ADC0 repe cmpsb (the flags 0032ADC2 uses)
    if (!(f_32ADC2)) {  // 0032ADC2 jnz 0x0032ADDC
        c.edx = R32(0x95F8F8u);  // 0032ADC4 mov edx, [0x0095F8F8]
        c.ecx = R32(c.edx + 0x4u);  // 0032ADCA mov ecx, [edx+0x04]
        c.esi = R32(c.ecx + 0x50u);  // 0032ADCD mov esi, [ecx+0x50]
        CallAt(c, 0x00223260, 0x0032ADD5);  // 0032ADD0 call 0x00223260
        c.ebp = Pop(c);  // 0032ADD5 pop ebp
        c.edi = Pop(c);  // 0032ADD6 pop edi
        c.esi = Pop(c);  // 0032ADD7 pop esi
        c.ebx = Pop(c);  // 0032ADD8 pop ebx
        return Ret(c, 0x4);  // 0032ADD9 ret 0x04
    }
    c.edi = 0x82CCA8u;  // 0032ADDC mov edi, 0x82CCA8
    c.esi = c.edx;  // 0032ADE1 mov esi, edx
    c.ecx = 0x1Bu;  // 0032ADE3 mov ecx, 0x1B
    c.ebx = 0u;  // 0032ADE8 xor ebx, ebx
    { const uint32_t d = c.df ? 0xFFFFFFFFu : 1u; f_32ADEA = true; while (c.ecx) { f_32ADEA = R8(c.esi) == R8(c.edi); c.esi += d, c.edi += d, c.ecx--; if (!f_32ADEA) break; } }  // 0032ADEA repe cmpsb
    f_32ADEC = !f_32ADEA;  // 0032ADEA repe cmpsb (the flags 0032ADEC uses)
    if (!(f_32ADEC)) {  // 0032ADEC jnz 0x0032AE06
        c.edx = R32(0x95F8FCu);  // 0032ADEE mov edx, [0x0095F8FC]
        c.ecx = R32(c.edx + 0x4u);  // 0032ADF4 mov ecx, [edx+0x04]
        c.esi = R32(c.ecx + 0x20u);  // 0032ADF7 mov esi, [ecx+0x20]
        CallAt(c, 0x00223140, 0x0032ADFF);  // 0032ADFA call 0x00223140
        c.ebp = Pop(c);  // 0032ADFF pop ebp
        c.edi = Pop(c);  // 0032AE00 pop edi
        c.esi = Pop(c);  // 0032AE01 pop esi
        c.ebx = Pop(c);  // 0032AE02 pop ebx
        return Ret(c, 0x4);  // 0032AE03 ret 0x04
    }
    c.edi = 0x82CC94u;  // 0032AE06 mov edi, 0x82CC94
    c.esi = c.edx;  // 0032AE0B mov esi, edx
    c.ecx = 0x12u;  // 0032AE0D mov ecx, 0x12
    c.ebx = 0u;  // 0032AE12 xor ebx, ebx
    { const uint32_t d = c.df ? 0xFFFFFFFFu : 1u; f_32AE14 = true; while (c.ecx) { f_32AE14 = R8(c.esi) == R8(c.edi); c.esi += d, c.edi += d, c.ecx--; if (!f_32AE14) break; } }  // 0032AE14 repe cmpsb
    f_32AE16 = !f_32AE14;  // 0032AE14 repe cmpsb (the flags 0032AE16 uses)
    if (!(f_32AE16)) {  // 0032AE16 jnz 0x0032AE30
        c.edx = R32(0x95F8F8u);  // 0032AE18 mov edx, [0x0095F8F8]
        c.ecx = R32(c.edx + 0x4u);  // 0032AE1E mov ecx, [edx+0x04]
        c.esi = R32(c.ecx + 0x18u);  // 0032AE21 mov esi, [ecx+0x18]
        CallAt(c, 0x00327FD0, 0x0032AE29);  // 0032AE24 call 0x00327FD0
        c.ebp = Pop(c);  // 0032AE29 pop ebp
        c.edi = Pop(c);  // 0032AE2A pop edi
        c.esi = Pop(c);  // 0032AE2B pop esi
        c.ebx = Pop(c);  // 0032AE2C pop ebx
        return Ret(c, 0x4);  // 0032AE2D ret 0x04
    }
    c.edi = 0x82CC80u;  // 0032AE30 mov edi, 0x82CC80
    c.esi = c.edx;  // 0032AE35 mov esi, edx
    c.ecx = 0x11u;  // 0032AE37 mov ecx, 0x11
    c.ebx = 0u;  // 0032AE3C xor ebx, ebx
    { const uint32_t d = c.df ? 0xFFFFFFFFu : 1u; f_32AE3E = true; while (c.ecx) { f_32AE3E = R8(c.esi) == R8(c.edi); c.esi += d, c.edi += d, c.ecx--; if (!f_32AE3E) break; } }  // 0032AE3E repe cmpsb
    f_32AE40 = !f_32AE3E;  // 0032AE3E repe cmpsb (the flags 0032AE40 uses)
    if (!(f_32AE40)) {  // 0032AE40 jnz 0x0032AE5A
        c.edx = R32(0x95F8F8u);  // 0032AE42 mov edx, [0x0095F8F8]
        c.ecx = R32(c.edx + 0x4u);  // 0032AE48 mov ecx, [edx+0x04]
        c.ecx = R32(c.ecx + 0x1Cu);  // 0032AE4B mov ecx, [ecx+0x1C]
        CallAt(c, 0x00327DE0, 0x0032AE53);  // 0032AE4E call 0x00327DE0
        c.ebp = Pop(c);  // 0032AE53 pop ebp
        c.edi = Pop(c);  // 0032AE54 pop edi
        c.esi = Pop(c);  // 0032AE55 pop esi
        c.ebx = Pop(c);  // 0032AE56 pop ebx
        return Ret(c, 0x4);  // 0032AE57 ret 0x04
    }
    c.edi = 0x82CC5Cu;  // 0032AE5A mov edi, 0x82CC5C
    c.esi = c.edx;  // 0032AE5F mov esi, edx
    c.ecx = 0x24u;  // 0032AE61 mov ecx, 0x24
    c.ebx = 0u;  // 0032AE66 xor ebx, ebx
    { const uint32_t d = c.df ? 0xFFFFFFFFu : 1u; f_32AE68 = true; while (c.ecx) { f_32AE68 = R8(c.esi) == R8(c.edi); c.esi += d, c.edi += d, c.ecx--; if (!f_32AE68) break; } }  // 0032AE68 repe cmpsb
    f_32AE6A = !f_32AE68;  // 0032AE68 repe cmpsb (the flags 0032AE6A uses)
    if (!(f_32AE6A)) {  // 0032AE6A jnz 0x0032AE7F
        c.edx = R32(c.esp + 0x14u);  // 0032AE6C mov edx, [esp+0x14]
        c.edi = R32(c.edx + 0x24u);  // 0032AE70 mov edi, [edx+0x24]
        CallAt(c, 0x00325C90, 0x0032AE78);  // 0032AE73 call 0x00325C90
        c.ebp = Pop(c);  // 0032AE78 pop ebp
        c.edi = Pop(c);  // 0032AE79 pop edi
        c.esi = Pop(c);  // 0032AE7A pop esi
        c.ebx = Pop(c);  // 0032AE7B pop ebx
        return Ret(c, 0x4);  // 0032AE7C ret 0x04
    }
    c.edi = 0x82CC4Cu;  // 0032AE7F mov edi, 0x82CC4C
    c.esi = c.edx;  // 0032AE84 mov esi, edx
    c.ecx = 0xFu;  // 0032AE86 mov ecx, 0x0F
    c.ebx = 0u;  // 0032AE8B xor ebx, ebx
    { const uint32_t d = c.df ? 0xFFFFFFFFu : 1u; f_32AE8D = true; while (c.ecx) { f_32AE8D = R8(c.esi) == R8(c.edi); c.esi += d, c.edi += d, c.ecx--; if (!f_32AE8D) break; } }  // 0032AE8D repe cmpsb
    f_32AE8F = !f_32AE8D;  // 0032AE8D repe cmpsb (the flags 0032AE8F uses)
    if (!(f_32AE8F)) {  // 0032AE8F jnz 0x0032AEA5
        c.ecx = R32(c.esp + 0x14u);  // 0032AE91 mov ecx, [esp+0x14]
        c.ecx = R32(c.ecx + 0x20u);  // 0032AE95 mov ecx, [ecx+0x20]
        c.edx = R32(c.ecx);  // 0032AE98 mov edx, [ecx]
        c.ebp = Pop(c);  // 0032AE9A pop ebp
        c.edi = Pop(c);  // 0032AE9B pop edi
        c.esi = Pop(c);  // 0032AE9C pop esi
        c.ebx = Pop(c);  // 0032AE9D pop ebx
        W32(c.esp + 0x4u, c.eax);  // 0032AE9E mov [esp+0x04], eax
        return Jump(c, R32(c.edx + 0x4u));  // 0032AEA2 jmp [edx+0x04]
    }
    c.edi = 0x82CC34u;  // 0032AEA5 mov edi, 0x82CC34
    c.esi = c.edx;  // 0032AEAA mov esi, edx
    c.ecx = 0x15u;  // 0032AEAC mov ecx, 0x15
    c.ebx = 0u;  // 0032AEB1 xor ebx, ebx
    { const uint32_t d = c.df ? 0xFFFFFFFFu : 1u; f_32AEB3 = true; while (c.ecx) { f_32AEB3 = R8(c.esi) == R8(c.edi); c.esi += d, c.edi += d, c.ecx--; if (!f_32AEB3) break; } }  // 0032AEB3 repe cmpsb
    f_32AEB5 = !f_32AEB3;  // 0032AEB3 repe cmpsb (the flags 0032AEB5 uses)
    if (!(f_32AEB5)) {  // 0032AEB5 jnz 0x0032AECD
        c.ecx = R32(c.esp + 0x14u);  // 0032AEB7 mov ecx, [esp+0x14]
        c.edx = R32(c.ecx + 0x20u);  // 0032AEBB mov edx, [ecx+0x20]
        c.ecx = R32(c.edx + 0x24u);  // 0032AEBE mov ecx, [edx+0x24]
        CallAt(c, 0x00323160, 0x0032AEC6);  // 0032AEC1 call 0x00323160
        c.ebp = Pop(c);  // 0032AEC6 pop ebp
        c.edi = Pop(c);  // 0032AEC7 pop edi
        c.esi = Pop(c);  // 0032AEC8 pop esi
        c.ebx = Pop(c);  // 0032AEC9 pop ebx
        return Ret(c, 0x4);  // 0032AECA ret 0x04
    }
    c.esi = c.edx;  // 0032AECD mov esi, edx
    c.edi = 0x82CC18u;  // 0032AECF mov edi, 0x82CC18
    c.ecx = 0x19u;  // 0032AED4 mov ecx, 0x19
    c.edx = 0u;  // 0032AED9 xor edx, edx
    { const uint32_t d = c.df ? 0xFFFFFFFFu : 1u; f_32AEDB = true; while (c.ecx) { f_32AEDB = R8(c.esi) == R8(c.edi); c.esi += d, c.edi += d, c.ecx--; if (!f_32AEDB) break; } }  // 0032AEDB repe cmpsb
    f_32AEDD = !f_32AEDB;  // 0032AEDB repe cmpsb (the flags 0032AEDD uses)
    if (!(f_32AEDD)) {  // 0032AEDD jnz 0x0032AEF7
        c.ecx = R32(0x95F8F8u);  // 0032AEDF mov ecx, [0x0095F8F8]
        c.edx = R32(c.ecx + 0x4u);  // 0032AEE5 mov edx, [ecx+0x04]
        c.esi = R32(c.edx + 0x38u);  // 0032AEE8 mov esi, [edx+0x38]
        CallAt(c, 0x00325AC0, 0x0032AEF0);  // 0032AEEB call 0x00325AC0
        c.ebp = Pop(c);  // 0032AEF0 pop ebp
        c.edi = Pop(c);  // 0032AEF1 pop edi
        c.esi = Pop(c);  // 0032AEF2 pop esi
        c.ebx = Pop(c);  // 0032AEF3 pop ebx
        return Ret(c, 0x4);  // 0032AEF4 ret 0x04
    }
    if (c.eax == 0) goto loc_0032AF04;  // 0032AEF9 jz 0x0032AF04
    Push(c, 0x1u);  // 0032AEFB push 0x01
    c.esi = c.eax;  // 0032AEFD mov esi, eax
    CallAt(c, 0x000121D0, 0x0032AF04);  // 0032AEFF call 0x000121D0
loc_0032AF04:
    c.ebp = Pop(c);  // 0032AF04 pop ebp
    c.edi = Pop(c);  // 0032AF05 pop edi
    c.esi = Pop(c);  // 0032AF06 pop esi
    c.ebx = Pop(c);  // 0032AF07 pop ebx
    return Ret(c, 0x4);  // 0032AF08 ret 0x04
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0032A910) { decomp::FE_SetupPanel(ctx); }
