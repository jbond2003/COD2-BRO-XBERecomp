// ui / fe_setup, agent 2 round 54: large functions of docs/decomp/LARGE.md, instruction by instruction, drafted by
// tools/decomp/draft.py (each line keeps the instruction it comes from): the same registers, pushes and return addresses as
// the game. How each was checked is in its row of the batch table.
#include <cmath>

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

// FE_SetupBonusWeaponsMenu (00326970): the bonus weapons page put together: title, the choices for the ten kinds of weapon, their stamps, the help bar, name, number and info texts, the picture's quad and the full screen one
void FE_SetupBonusWeaponsMenu(X86Context& c) {
    Push(c, c.ecx);  // 00326970 push ecx
    Push(c, c.ebx);  // 00326971 push ebx
    Push(c, c.esi);  // 00326972 push esi
    Push(c, c.edi);  // 00326973 push edi
    c.edi = c.eax;  // 00326974 mov edi, eax
    c.esi = c.ecx;  // 00326976 mov esi, ecx
    Push(c, 0x2u);  // 00326978 push 0x02
    W32(c.esi + 0x34u, c.edi);  // 0032697A mov [esi+0x34], edi
    CallAt(c, 0x00310070, 0x00326982);  // 0032697D call 0x00310070
    c.eax = R32(c.esi + 0x34u);  // 00326982 mov eax, [esi+0x34]
    Push(c, c.eax);  // 00326985 push eax
    c.ebx = 0x82B6B0u;  // 00326986 mov ebx, 0x82B6B0
    CallAt(c, 0x003215C0, 0x00326990);  // 0032698B call 0x003215C0
    c.edx = R32(c.eax);  // 00326990 mov edx, [eax]
    Push(c, 0x82BBB8u);  // 00326992 push 0x82BBB8
    c.ecx = c.eax;  // 00326997 mov ecx, eax
    CallAt(c, R32(c.edx + 0x6Cu), 0x0032699C);  // 00326999 call [edx+0x6C]
    c.eax = R32(c.esi + 0x34u);  // 0032699C mov eax, [esi+0x34]
    Push(c, c.eax);  // 0032699F push eax
    CallAt(c, 0x003215C0, 0x003269A5);  // 003269A0 call 0x003215C0
    c.edx = R32(c.eax);  // 003269A5 mov edx, [eax]
    W8(c.esp + 0xCu, uint8_t(0x19u));  // 003269A7 mov byte ptr [esp+0x0C], 0x19
    W8(c.esp + 0xDu, uint8_t(0x21u));  // 003269AC mov byte ptr [esp+0x0D], 0x21
    W8(c.esp + 0xEu, uint8_t(0x28u));  // 003269B1 mov byte ptr [esp+0x0E], 0x28
    W8(c.esp + 0xFu, uint8_t(0xFFu));  // 003269B6 mov byte ptr [esp+0x0F], 0xFF
    c.ecx = R32(c.esp + 0xCu);  // 003269BB mov ecx, [esp+0x0C]
    Push(c, c.ecx);  // 003269BF push ecx
    c.ecx = c.eax;  // 003269C0 mov ecx, eax
    CallAt(c, R32(c.edx + 0x90u), 0x003269C8);  // 003269C2 call [edx+0x90]
    c.edx = R32(c.esi + 0x34u);  // 003269C8 mov edx, [esi+0x34]
    c.edi = R32(c.esi);  // 003269CB mov edi, [esi]
    Push(c, 0x0u);  // 003269CD push 0x00
    Push(c, c.edx);  // 003269CF push edx
    c.ebx = 0x82B6ACu;  // 003269D0 mov ebx, 0x82B6AC
    CallAt(c, 0x003215C0, 0x003269DA);  // 003269D5 call 0x003215C0
    Push(c, c.eax);  // 003269DA push eax
    Push(c, 0x0u);  // 003269DB push 0x00
    c.ecx = c.esi;  // 003269DD mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x003269E2);  // 003269DF call [edi+0x04]
    c.eax = R32(c.esi + 0x34u);  // 003269E2 mov eax, [esi+0x34]
    c.edi = R32(c.esi);  // 003269E5 mov edi, [esi]
    Push(c, 0x0u);  // 003269E7 push 0x00
    Push(c, c.eax);  // 003269E9 push eax
    c.ebx = 0x82B6A4u;  // 003269EA mov ebx, 0x82B6A4
    CallAt(c, 0x003215C0, 0x003269F4);  // 003269EF call 0x003215C0
    Push(c, c.eax);  // 003269F4 push eax
    Push(c, 0x1u);  // 003269F5 push 0x01
    c.ecx = c.esi;  // 003269F7 mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x003269FC);  // 003269F9 call [edi+0x04]
    c.ecx = R32(c.esi + 0x34u);  // 003269FC mov ecx, [esi+0x34]
    c.edi = R32(c.esi);  // 003269FF mov edi, [esi]
    Push(c, 0x0u);  // 00326A01 push 0x00
    Push(c, c.ecx);  // 00326A03 push ecx
    c.ebx = 0x82B6A0u;  // 00326A04 mov ebx, 0x82B6A0
    CallAt(c, 0x003215C0, 0x00326A0E);  // 00326A09 call 0x003215C0
    Push(c, c.eax);  // 00326A0E push eax
    Push(c, 0x2u);  // 00326A0F push 0x02
    c.ecx = c.esi;  // 00326A11 mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x00326A16);  // 00326A13 call [edi+0x04]
    c.edx = R32(c.esi + 0x34u);  // 00326A16 mov edx, [esi+0x34]
    c.edi = R32(c.esi);  // 00326A19 mov edi, [esi]
    Push(c, 0x0u);  // 00326A1B push 0x00
    Push(c, c.edx);  // 00326A1D push edx
    c.ebx = 0x82B698u;  // 00326A1E mov ebx, 0x82B698
    CallAt(c, 0x003215C0, 0x00326A28);  // 00326A23 call 0x003215C0
    Push(c, c.eax);  // 00326A28 push eax
    Push(c, 0x3u);  // 00326A29 push 0x03
    c.ecx = c.esi;  // 00326A2B mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x00326A30);  // 00326A2D call [edi+0x04]
    c.eax = R32(c.esi + 0x34u);  // 00326A30 mov eax, [esi+0x34]
    c.edi = R32(c.esi);  // 00326A33 mov edi, [esi]
    Push(c, 0x0u);  // 00326A35 push 0x00
    Push(c, c.eax);  // 00326A37 push eax
    c.ebx = 0x82B690u;  // 00326A38 mov ebx, 0x82B690
    CallAt(c, 0x003215C0, 0x00326A42);  // 00326A3D call 0x003215C0
    Push(c, c.eax);  // 00326A42 push eax
    Push(c, 0x4u);  // 00326A43 push 0x04
    c.ecx = c.esi;  // 00326A45 mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x00326A4A);  // 00326A47 call [edi+0x04]
    c.edi = R32(c.esi);  // 00326A4A mov edi, [esi]
    c.ecx = R32(c.esi + 0x34u);  // 00326A4C mov ecx, [esi+0x34]
    Push(c, 0x0u);  // 00326A4F push 0x00
    Push(c, c.ecx);  // 00326A51 push ecx
    c.ebx = 0x82B688u;  // 00326A52 mov ebx, 0x82B688
    CallAt(c, 0x003215C0, 0x00326A5C);  // 00326A57 call 0x003215C0
    Push(c, c.eax);  // 00326A5C push eax
    Push(c, 0x5u);  // 00326A5D push 0x05
    c.ecx = c.esi;  // 00326A5F mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x00326A64);  // 00326A61 call [edi+0x04]
    c.edx = R32(c.esi + 0x34u);  // 00326A64 mov edx, [esi+0x34]
    c.edi = R32(c.esi);  // 00326A67 mov edi, [esi]
    Push(c, 0x0u);  // 00326A69 push 0x00
    Push(c, c.edx);  // 00326A6B push edx
    c.ebx = 0x82B680u;  // 00326A6C mov ebx, 0x82B680
    CallAt(c, 0x003215C0, 0x00326A76);  // 00326A71 call 0x003215C0
    Push(c, c.eax);  // 00326A76 push eax
    Push(c, 0x6u);  // 00326A77 push 0x06
    c.ecx = c.esi;  // 00326A79 mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x00326A7E);  // 00326A7B call [edi+0x04]
    c.eax = R32(c.esi + 0x34u);  // 00326A7E mov eax, [esi+0x34]
    c.edi = R32(c.esi);  // 00326A81 mov edi, [esi]
    Push(c, 0x0u);  // 00326A83 push 0x00
    Push(c, c.eax);  // 00326A85 push eax
    c.ebx = 0x82B674u;  // 00326A86 mov ebx, 0x82B674
    CallAt(c, 0x003215C0, 0x00326A90);  // 00326A8B call 0x003215C0
    Push(c, c.eax);  // 00326A90 push eax
    Push(c, 0x7u);  // 00326A91 push 0x07
    c.ecx = c.esi;  // 00326A93 mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x00326A98);  // 00326A95 call [edi+0x04]
    c.ecx = R32(c.esi + 0x34u);  // 00326A98 mov ecx, [esi+0x34]
    c.edi = R32(c.esi);  // 00326A9B mov edi, [esi]
    Push(c, 0x0u);  // 00326A9D push 0x00
    Push(c, c.ecx);  // 00326A9F push ecx
    c.ebx = 0x82B668u;  // 00326AA0 mov ebx, 0x82B668
    CallAt(c, 0x003215C0, 0x00326AAA);  // 00326AA5 call 0x003215C0
    Push(c, c.eax);  // 00326AAA push eax
    Push(c, 0x8u);  // 00326AAB push 0x08
    c.ecx = c.esi;  // 00326AAD mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x00326AB2);  // 00326AAF call [edi+0x04]
    c.edx = R32(c.esi + 0x34u);  // 00326AB2 mov edx, [esi+0x34]
    c.edi = R32(c.esi);  // 00326AB5 mov edi, [esi]
    Push(c, 0x0u);  // 00326AB7 push 0x00
    Push(c, c.edx);  // 00326AB9 push edx
    c.ebx = 0x82B65Cu;  // 00326ABA mov ebx, 0x82B65C
    CallAt(c, 0x003215C0, 0x00326AC4);  // 00326ABF call 0x003215C0
    Push(c, c.eax);  // 00326AC4 push eax
    Push(c, 0x9u);  // 00326AC5 push 0x09
    c.ecx = c.esi;  // 00326AC7 mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x00326ACC);  // 00326AC9 call [edi+0x04]
    c.eax = R32(c.esi + 0x4u);  // 00326ACC mov eax, [esi+0x04]
    c.ecx = R32(c.eax);  // 00326ACF mov ecx, [eax]
    c.edx = R32(c.ecx);  // 00326AD1 mov edx, [ecx]
    Push(c, 0x82B77Cu);  // 00326AD3 push 0x82B77C
    CallAt(c, R32(c.edx + 0x30u), 0x00326ADB);  // 00326AD8 call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 00326ADB mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x4u);  // 00326ADE mov ecx, [eax+0x04]
    c.edx = R32(c.ecx);  // 00326AE1 mov edx, [ecx]
    Push(c, 0x82B768u);  // 00326AE3 push 0x82B768
    CallAt(c, R32(c.edx + 0x30u), 0x00326AEB);  // 00326AE8 call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 00326AEB mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x8u);  // 00326AEE mov ecx, [eax+0x08]
    c.edx = R32(c.ecx);  // 00326AF1 mov edx, [ecx]
    Push(c, 0x82B758u);  // 00326AF3 push 0x82B758
    CallAt(c, R32(c.edx + 0x30u), 0x00326AFB);  // 00326AF8 call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 00326AFB mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0xCu);  // 00326AFE mov ecx, [eax+0x0C]
    c.edx = R32(c.ecx);  // 00326B01 mov edx, [ecx]
    Push(c, 0x82B744u);  // 00326B03 push 0x82B744
    CallAt(c, R32(c.edx + 0x30u), 0x00326B0B);  // 00326B08 call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 00326B0B mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x10u);  // 00326B0E mov ecx, [eax+0x10]
    c.edx = R32(c.ecx);  // 00326B11 mov edx, [ecx]
    Push(c, 0x82B730u);  // 00326B13 push 0x82B730
    CallAt(c, R32(c.edx + 0x30u), 0x00326B1B);  // 00326B18 call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 00326B1B mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x14u);  // 00326B1E mov ecx, [eax+0x14]
    c.edx = R32(c.ecx);  // 00326B21 mov edx, [ecx]
    Push(c, 0x82B71Cu);  // 00326B23 push 0x82B71C
    CallAt(c, R32(c.edx + 0x30u), 0x00326B2B);  // 00326B28 call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 00326B2B mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x18u);  // 00326B2E mov ecx, [eax+0x18]
    c.edx = R32(c.ecx);  // 00326B31 mov edx, [ecx]
    Push(c, 0x82B708u);  // 00326B33 push 0x82B708
    CallAt(c, R32(c.edx + 0x30u), 0x00326B3B);  // 00326B38 call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 00326B3B mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x1Cu);  // 00326B3E mov ecx, [eax+0x1C]
    c.edx = R32(c.ecx);  // 00326B41 mov edx, [ecx]
    Push(c, 0x82B6F0u);  // 00326B43 push 0x82B6F0
    CallAt(c, R32(c.edx + 0x30u), 0x00326B4B);  // 00326B48 call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 00326B4B mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x20u);  // 00326B4E mov ecx, [eax+0x20]
    c.edx = R32(c.ecx);  // 00326B51 mov edx, [ecx]
    Push(c, 0x82B6D8u);  // 00326B53 push 0x82B6D8
    CallAt(c, R32(c.edx + 0x30u), 0x00326B5B);  // 00326B58 call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 00326B5B mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x24u);  // 00326B5E mov ecx, [eax+0x24]
    c.edx = R32(c.ecx);  // 00326B61 mov edx, [ecx]
    Push(c, 0x82B6C0u);  // 00326B63 push 0x82B6C0
    CallAt(c, R32(c.edx + 0x30u), 0x00326B6B);  // 00326B68 call [edx+0x30]
    c.eax = R32(c.esi + 0x34u);  // 00326B6B mov eax, [esi+0x34]
    Push(c, 0x82BA98u);  // 00326B6E push 0x82BA98
    c.edi = c.esi + 0x50u;  // 00326B73 lea edi, [esi+0x50]
    CallAt(c, 0x00321650, 0x00326B7B);  // 00326B76 call 0x00321650
    W32(c.edi, c.eax);  // 00326B7B mov [edi], eax
    c.eax = R32(c.esi + 0x34u);  // 00326B7D mov eax, [esi+0x34]
    Push(c, 0x82B8A8u);  // 00326B80 push 0x82B8A8
    CallAt(c, 0x00321650, 0x00326B8A);  // 00326B85 call 0x00321650
    W32(c.esi + 0x54u, c.eax);  // 00326B8A mov [esi+0x54], eax
    c.eax = R32(c.esi + 0x34u);  // 00326B8D mov eax, [esi+0x34]
    Push(c, 0x82B89Cu);  // 00326B90 push 0x82B89C
    CallAt(c, 0x00321650, 0x00326B9A);  // 00326B95 call 0x00321650
    W32(c.esi + 0x58u, c.eax);  // 00326B9A mov [esi+0x58], eax
    c.eax = R32(c.esi + 0x34u);  // 00326B9D mov eax, [esi+0x34]
    Push(c, 0x82B890u);  // 00326BA0 push 0x82B890
    CallAt(c, 0x00321650, 0x00326BAA);  // 00326BA5 call 0x00321650
    W32(c.esi + 0x5Cu, c.eax);  // 00326BAA mov [esi+0x5C], eax
    c.eax = R32(c.esi + 0x34u);  // 00326BAD mov eax, [esi+0x34]
    Push(c, 0x82B884u);  // 00326BB0 push 0x82B884
    CallAt(c, 0x00321650, 0x00326BBA);  // 00326BB5 call 0x00321650
    W32(c.esi + 0x60u, c.eax);  // 00326BBA mov [esi+0x60], eax
    c.eax = R32(c.esi + 0x34u);  // 00326BBD mov eax, [esi+0x34]
    Push(c, 0x82B878u);  // 00326BC0 push 0x82B878
    CallAt(c, 0x00321650, 0x00326BCA);  // 00326BC5 call 0x00321650
    W32(c.esi + 0x64u, c.eax);  // 00326BCA mov [esi+0x64], eax
    c.eax = R32(c.esi + 0x34u);  // 00326BCD mov eax, [esi+0x34]
    Push(c, 0x82B86Cu);  // 00326BD0 push 0x82B86C
    CallAt(c, 0x00321650, 0x00326BDA);  // 00326BD5 call 0x00321650
    W32(c.esi + 0x68u, c.eax);  // 00326BDA mov [esi+0x68], eax
    c.eax = R32(c.esi + 0x34u);  // 00326BDD mov eax, [esi+0x34]
    Push(c, 0x82B650u);  // 00326BE0 push 0x82B650
    CallAt(c, 0x00321650, 0x00326BEA);  // 00326BE5 call 0x00321650
    W32(c.esi + 0x6Cu, c.eax);  // 00326BEA mov [esi+0x6C], eax
    c.eax = R32(c.esi + 0x34u);  // 00326BED mov eax, [esi+0x34]
    Push(c, 0x82B644u);  // 00326BF0 push 0x82B644
    CallAt(c, 0x00321650, 0x00326BFA);  // 00326BF5 call 0x00321650
    W32(c.esi + 0x70u, c.eax);  // 00326BFA mov [esi+0x70], eax
    c.eax = R32(c.esi + 0x34u);  // 00326BFD mov eax, [esi+0x34]
    Push(c, 0x82B634u);  // 00326C00 push 0x82B634
    CallAt(c, 0x00321650, 0x00326C0A);  // 00326C05 call 0x00321650
    W32(c.esi + 0x74u, c.eax);  // 00326C0A mov [esi+0x74], eax
    c.ebx = 0xAu;  // 00326C0D mov ebx, 0x0A
loc_00326C12:
    c.ecx = R32(c.edi);  // 00326C12 mov ecx, [edi]
    c.eax = R32(c.ecx);  // 00326C14 mov eax, [ecx]
    Push(c, 0x0u);  // 00326C16 push 0x00
    CallAt(c, R32(c.eax + 0x7Cu), 0x00326C1B);  // 00326C18 call [eax+0x7C]
    c.edi = c.edi + 0x4u;  // 00326C1B add edi, 0x04
    c.ebx = c.ebx - 1u;  // 00326C1E dec ebx
    if (c.ebx != 0) goto loc_00326C12;  // 00326C1F jnz 0x00326C12
    c.ecx = R32(c.esi + 0x34u);  // 00326C21 mov ecx, [esi+0x34]
    Push(c, c.ecx);  // 00326C24 push ecx
    c.ebx = 0x82CBD0u;  // 00326C25 mov ebx, 0x82CBD0
    CallAt(c, 0x003215C0, 0x00326C2F);  // 00326C2A call 0x003215C0
    Push(c, 0x98u);  // 00326C2F push 0x98
    c.edi = c.eax;  // 00326C34 mov edi, eax
    CallAt(c, 0x00042C10, 0x00326C3B);  // 00326C36 call 0x00042C10
    c.ebx = c.eax;  // 00326C3B mov ebx, eax
    c.esp = c.esp + 0x4u;  // 00326C3D add esp, 0x04
    if (c.ebx != 0) {  // 00326C42 jz 0x00326C9B
        c.edx = R32(c.edi);  // 00326C44 mov edx, [edi]
        c.eax = c.esp + 0xCu;  // 00326C46 lea eax, [esp+0x0C]
        Push(c, c.eax);  // 00326C4A push eax
        c.ecx = c.edi;  // 00326C4B mov ecx, edi
        CallAt(c, R32(c.edx + 0xB4u), 0x00326C53);  // 00326C4D call [edx+0xB4]
        c.ecx = R32(c.eax);  // 00326C53 mov ecx, [eax]
        c.edx = R32(c.edi);  // 00326C55 mov edx, [edi]
        Push(c, c.ecx);  // 00326C57 push ecx
        c.ecx = c.edi;  // 00326C58 mov ecx, edi
        CallAt(c, R32(c.edx + 0xA4u), 0x00326C60);  // 00326C5A call [edx+0xA4]
        c.eax = R32(c.edi);  // 00326C60 mov eax, [edi]
        Push(c, c.ecx);  // 00326C62 push ecx
        FstpF(c, c.esp);  // 00326C63 fstp [esp]
        Push(c, 0x0u);  // 00326C66 push 0x00
        Push(c, 0x0u);  // 00326C68 push 0x00
        c.ecx = c.edi;  // 00326C6A mov ecx, edi
        CallAt(c, R32(c.eax + 0xCCu), 0x00326C72);  // 00326C6C call [eax+0xCC]
        c.edx = R32(c.edi);  // 00326C72 mov edx, [edi]
        Push(c, c.ecx);  // 00326C74 push ecx
        c.ecx = c.edi;  // 00326C75 mov ecx, edi
        FstpF(c, c.esp);  // 00326C77 fstp [esp]
        CallAt(c, R32(c.edx + 0xC8u), 0x00326C80);  // 00326C7A call [edx+0xC8]
        c.eax = R32(c.edi);  // 00326C80 mov eax, [edi]
        Push(c, c.ecx);  // 00326C82 push ecx
        c.ecx = c.edi;  // 00326C83 mov ecx, edi
        FstpF(c, c.esp);  // 00326C85 fstp [esp]
        CallAt(c, R32(c.eax + 0xB0u), 0x00326C8E);  // 00326C88 call [eax+0xB0]
        Push(c, c.eax);  // 00326C8E push eax
        Push(c, c.ebx);  // 00326C8F push ebx
        c.ecx = 0u;  // 00326C90 xor ecx, ecx
        c.edx = 0u;  // 00326C92 xor edx, edx
        CallAt(c, 0x00320690, 0x00326C99);  // 00326C94 call 0x00320690
        goto loc_00326C9D;  // 00326C99 jmp 0x00326C9D
    }
    c.eax = 0u;  // 00326C9B xor eax, eax
loc_00326C9D:
    W32(c.esi + 0x38u, c.eax);  // 00326C9D mov [esi+0x38], eax
    c.edx = R32(c.eax);  // 00326CA0 mov edx, [eax]
    Push(c, 0x1u);  // 00326CA2 push 0x01
    c.ecx = c.eax;  // 00326CA4 mov ecx, eax
    CallAt(c, R32(c.edx + 0x13Cu), 0x00326CAC);  // 00326CA6 call [edx+0x13C]
    c.ecx = R32(c.esi + 0x38u);  // 00326CAC mov ecx, [esi+0x38]
    c.eax = R32(c.ecx);  // 00326CAF mov eax, [ecx]
    Push(c, 0x82B618u);  // 00326CB1 push 0x82B618
    CallAt(c, R32(c.eax + 0x6Cu), 0x00326CB9);  // 00326CB6 call [eax+0x6C]
    c.ecx = R32(c.esi + 0x34u);  // 00326CB9 mov ecx, [esi+0x34]
    Push(c, c.ecx);  // 00326CBC push ecx
    c.ebx = 0x82B608u;  // 00326CBD mov ebx, 0x82B608
    CallAt(c, 0x003215C0, 0x00326CC7);  // 00326CC2 call 0x003215C0
    W32(c.esi + 0x3Cu, c.eax);  // 00326CC7 mov [esi+0x3C], eax
    c.edx = R32(c.eax);  // 00326CCA mov edx, [eax]
    Push(c, 0x82B5F4u);  // 00326CCC push 0x82B5F4
    c.ecx = c.eax;  // 00326CD1 mov ecx, eax
    CallAt(c, R32(c.edx + 0x6Cu), 0x00326CD6);  // 00326CD3 call [edx+0x6C]
    c.ecx = R32(c.esi + 0x3Cu);  // 00326CD6 mov ecx, [esi+0x3C]
    c.eax = R32(c.ecx);  // 00326CD9 mov eax, [ecx]
    W8(c.esp + 0xCu, uint8_t(0x19u));  // 00326CDB mov byte ptr [esp+0x0C], 0x19
    W8(c.esp + 0xDu, uint8_t(0x21u));  // 00326CE0 mov byte ptr [esp+0x0D], 0x21
    W8(c.esp + 0xEu, uint8_t(0x28u));  // 00326CE5 mov byte ptr [esp+0x0E], 0x28
    W8(c.esp + 0xFu, uint8_t(0xFFu));  // 00326CEA mov byte ptr [esp+0x0F], 0xFF
    c.edx = R32(c.esp + 0xCu);  // 00326CEF mov edx, [esp+0x0C]
    Push(c, c.edx);  // 00326CF3 push edx
    CallAt(c, R32(c.eax + 0x90u), 0x00326CFA);  // 00326CF4 call [eax+0x90]
    c.eax = R32(c.esi + 0x34u);  // 00326CFA mov eax, [esi+0x34]
    Push(c, c.eax);  // 00326CFD push eax
    c.ebx = 0x82BA30u;  // 00326CFE mov ebx, 0x82BA30
    CallAt(c, 0x003215C0, 0x00326D08);  // 00326D03 call 0x003215C0
    W8(c.esp + 0xCu, uint8_t(0x19u));  // 00326D08 mov byte ptr [esp+0x0C], 0x19
    W8(c.esp + 0xDu, uint8_t(0x21u));  // 00326D0D mov byte ptr [esp+0x0D], 0x21
    W8(c.esp + 0xEu, uint8_t(0x28u));  // 00326D12 mov byte ptr [esp+0x0E], 0x28
    W8(c.esp + 0xFu, uint8_t(0xFFu));  // 00326D17 mov byte ptr [esp+0x0F], 0xFF
    c.ecx = R32(c.esp + 0xCu);  // 00326D1C mov ecx, [esp+0x0C]
    W32(c.esi + 0x40u, c.eax);  // 00326D20 mov [esi+0x40], eax
    c.edx = R32(c.eax);  // 00326D23 mov edx, [eax]
    Push(c, c.ecx);  // 00326D25 push ecx
    c.ecx = c.eax;  // 00326D26 mov ecx, eax
    CallAt(c, R32(c.edx + 0x90u), 0x00326D2E);  // 00326D28 call [edx+0x90]
    c.edx = R32(c.esi + 0x34u);  // 00326D2E mov edx, [esi+0x34]
    Push(c, c.edx);  // 00326D31 push edx
    c.ebx = 0x82B5E4u;  // 00326D32 mov ebx, 0x82B5E4
    CallAt(c, 0x003215C0, 0x00326D3C);  // 00326D37 call 0x003215C0
    Push(c, 0x98u);  // 00326D3C push 0x98
    c.edi = c.eax;  // 00326D41 mov edi, eax
    CallAt(c, 0x00042C10, 0x00326D48);  // 00326D43 call 0x00042C10
    c.ebx = c.eax;  // 00326D48 mov ebx, eax
    c.esp = c.esp + 0x4u;  // 00326D4A add esp, 0x04
    if (c.ebx != 0) {  // 00326D4F jz 0x00326DAE
        c.eax = R32(c.edi);  // 00326D51 mov eax, [edi]
        c.ecx = c.esp + 0xCu;  // 00326D53 lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 00326D57 push ecx
        c.ecx = c.edi;  // 00326D58 mov ecx, edi
        CallAt(c, R32(c.eax + 0xB4u), 0x00326D60);  // 00326D5A call [eax+0xB4]
        c.edx = R32(c.eax);  // 00326D60 mov edx, [eax]
        c.eax = R32(c.edi);  // 00326D62 mov eax, [edi]
        Push(c, c.edx);  // 00326D64 push edx
        c.ecx = c.edi;  // 00326D65 mov ecx, edi
        CallAt(c, R32(c.eax + 0xA4u), 0x00326D6D);  // 00326D67 call [eax+0xA4]
        c.edx = R32(c.edi);  // 00326D6D mov edx, [edi]
        Push(c, c.ecx);  // 00326D6F push ecx
        FstpF(c, c.esp);  // 00326D70 fstp [esp]
        Push(c, 0x0u);  // 00326D73 push 0x00
        Push(c, 0x0u);  // 00326D75 push 0x00
        c.ecx = c.edi;  // 00326D77 mov ecx, edi
        CallAt(c, R32(c.edx + 0xCCu), 0x00326D7F);  // 00326D79 call [edx+0xCC]
        c.eax = R32(c.edi);  // 00326D7F mov eax, [edi]
        Push(c, c.ecx);  // 00326D81 push ecx
        c.ecx = c.edi;  // 00326D82 mov ecx, edi
        FstpF(c, c.esp);  // 00326D84 fstp [esp]
        CallAt(c, R32(c.eax + 0xC8u), 0x00326D8D);  // 00326D87 call [eax+0xC8]
        c.edx = R32(c.edi);  // 00326D8D mov edx, [edi]
        Push(c, c.ecx);  // 00326D8F push ecx
        c.ecx = c.edi;  // 00326D90 mov ecx, edi
        FstpF(c, c.esp);  // 00326D92 fstp [esp]
        CallAt(c, R32(c.edx + 0xB0u), 0x00326D9B);  // 00326D95 call [edx+0xB0]
        Push(c, c.eax);  // 00326D9B push eax
        Push(c, c.ebx);  // 00326D9C push ebx
        c.ecx = 0x40u;  // 00326D9D mov ecx, 0x40
        c.edx = 0x10u;  // 00326DA2 mov edx, 0x10
        CallAt(c, 0x00320690, 0x00326DAC);  // 00326DA7 call 0x00320690
        goto loc_00326DB0;  // 00326DAC jmp 0x00326DB0
    }
    c.eax = 0u;  // 00326DAE xor eax, eax
loc_00326DB0:
    W32(c.esi + 0x44u, c.eax);  // 00326DB0 mov [esi+0x44], eax
    c.edx = R32(c.eax);  // 00326DB3 mov edx, [eax]
    Push(c, 0x6u);  // 00326DB5 push 0x06
    c.ecx = c.eax;  // 00326DB7 mov ecx, eax
    CallAt(c, R32(c.edx + 0x13Cu), 0x00326DBF);  // 00326DB9 call [edx+0x13C]
    c.ecx = R32(c.esi + 0x44u);  // 00326DBF mov ecx, [esi+0x44]
    c.eax = R32(c.ecx);  // 00326DC2 mov eax, [ecx]
    Push(c, 0xBF800000u);  // 00326DC4 push 0xBF800000
    Push(c, 0x12Cu);  // 00326DC9 push 0x12C
    Push(c, 0x82B5D0u);  // 00326DCE push 0x82B5D0
    CallAt(c, R32(c.eax + 0x140u), 0x00326DD9);  // 00326DD3 call [eax+0x140]
    c.ecx = R32(c.esi + 0x44u);  // 00326DD9 mov ecx, [esi+0x44]
    c.edx = R32(c.ecx);  // 00326DDC mov edx, [ecx]
    W8(c.esp + 0xCu, uint8_t(0x19u));  // 00326DDE mov byte ptr [esp+0x0C], 0x19
    W8(c.esp + 0xDu, uint8_t(0x21u));  // 00326DE3 mov byte ptr [esp+0x0D], 0x21
    W8(c.esp + 0xEu, uint8_t(0x28u));  // 00326DE8 mov byte ptr [esp+0x0E], 0x28
    W8(c.esp + 0xFu, uint8_t(0xFFu));  // 00326DED mov byte ptr [esp+0x0F], 0xFF
    c.eax = R32(c.esp + 0xCu);  // 00326DF2 mov eax, [esp+0x0C]
    Push(c, c.eax);  // 00326DF6 push eax
    CallAt(c, R32(c.edx + 0x90u), 0x00326DFD);  // 00326DF7 call [edx+0x90]
    c.eax = R32(c.esi + 0x34u);  // 00326DFD mov eax, [esi+0x34]
    Push(c, 0x82BA40u);  // 00326E00 push 0x82BA40
    CallAt(c, 0x00321650, 0x00326E0A);  // 00326E05 call 0x00321650
    c.edi = c.eax;  // 00326E0A mov edi, eax
    c.edx = R32(c.edi);  // 00326E0C mov edx, [edi]
    c.ecx = c.edi;  // 00326E0E mov ecx, edi
    CallAt(c, R32(c.edx + 0xB0u), 0x00326E16);  // 00326E10 call [edx+0xB0]
    CallAt(c, 0x001F0BF4, 0x00326E1B);  // 00326E16 call 0x001F0BF4
    W32(c.esi + 0x184u, c.eax);  // 00326E1B mov [esi+0x184], eax
    c.eax = R32(c.edi);  // 00326E21 mov eax, [edi]
    c.ecx = c.edi;  // 00326E23 mov ecx, edi
    CallAt(c, R32(c.eax + 0xB4u), 0x00326E2B);  // 00326E25 call [eax+0xB4]
    CallAt(c, 0x001F0BF4, 0x00326E30);  // 00326E2B call 0x001F0BF4
    W32(c.esi + 0x188u, c.eax);  // 00326E30 mov [esi+0x188], eax
    c.edx = R32(c.edi);  // 00326E36 mov edx, [edi]
    c.ecx = c.edi;  // 00326E38 mov ecx, edi
    CallAt(c, R32(c.edx + 0x9Cu), 0x00326E40);  // 00326E3A call [edx+0x9C]
    { uint32_t ea = (uint32_t)(c.esi + 0x184u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00326E40 fild [esi+0x184]
    { uint32_t ea = (uint32_t)(0x83ECB0u); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint64_t>(ea)))); }  // 00326E46 fmul [0x0083ECB0]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Sub(d, s)); x87_pop(c); }  // 00326E4C fsubp st1, st0
    CallAt(c, 0x001F0BF4, 0x00326E53);  // 00326E4E call 0x001F0BF4
    W32(c.esi + 0x18Cu, c.eax);  // 00326E53 mov [esi+0x18C], eax
    c.eax = R32(c.edi);  // 00326E59 mov eax, [edi]
    c.ecx = c.edi;  // 00326E5B mov ecx, edi
    CallAt(c, R32(c.eax + 0xA0u), 0x00326E63);  // 00326E5D call [eax+0xA0]
    { uint32_t ea = (uint32_t)(c.esi + 0x188u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00326E63 fild [esi+0x188]
    { uint32_t ea = (uint32_t)(0x83ECB0u); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint64_t>(ea)))); }  // 00326E69 fmul [0x0083ECB0]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Sub(d, s)); x87_pop(c); }  // 00326E6F fsubp st1, st0
    CallAt(c, 0x001F0BF4, 0x00326E76);  // 00326E71 call 0x001F0BF4
    W32(c.esi + 0x190u, c.eax);  // 00326E76 mov [esi+0x190], eax
    c.edx = R32(c.edi);  // 00326E7C mov edx, [edi]
    Push(c, 0x0u);  // 00326E7E push 0x00
    c.ecx = c.edi;  // 00326E80 mov ecx, edi
    CallAt(c, R32(c.edx + 0x7Cu), 0x00326E85);  // 00326E82 call [edx+0x7C]
    c.edi = c.esi + 0xBCu;  // 00326E85 lea edi, [esi+0xBC]
    Push(c, c.edi);  // 00326E8B push edi
    CallAt(c, 0x0005DDB0, 0x00326E91);  // 00326E8C call 0x0005DDB0
    c.eax = R32(c.esi + 0x190u);  // 00326E91 mov eax, [esi+0x190]
    c.edx = R32(c.esi + 0x188u);  // 00326E97 mov edx, [esi+0x188]
    c.ecx = R32(c.esi + 0x18Cu);  // 00326E9D mov ecx, [esi+0x18C]
    c.edx = c.edx + c.eax;  // 00326EA3 add edx, eax
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 00326EA5 cvtsi2ss xmm0, edx
    c.edx = R32(c.esi + 0x184u);  // 00326EA9 mov edx, [esi+0x184]
    W32(c.esp, c.xmm[0].u[0]);  // 00326EAF movss [esp], xmm0
    c.esp = c.esp - 0xCu;  // 00326EB4 sub esp, 0x0C
    c.edx = c.edx + c.ecx;  // 00326EB7 add edx, ecx
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 00326EB9 cvtsi2ss xmm0, edx
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00326EBD movss [esp+0x08], xmm0
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00326EC3 cvtsi2ss xmm0, eax
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00326EC7 movss [esp+0x04], xmm0
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 00326ECD cvtsi2ss xmm0, ecx
    W32(c.esp, c.xmm[0].u[0]);  // 00326ED1 movss [esp], xmm0
    Push(c, c.edi);  // 00326ED6 push edi
    CallAt(c, 0x0005DED0, 0x00326EDC);  // 00326ED7 call 0x0005DED0
    Push(c, 0x0u);  // 00326EDC push 0x00
    Push(c, c.edi);  // 00326EDE push edi
    CallAt(c, 0x0005DF20, 0x00326EE4);  // 00326EDF call 0x0005DF20
    c.esi = c.esi + 0x120u;  // 00326EE4 add esi, 0x120
    Push(c, c.esi);  // 00326EEA push esi
    CallAt(c, 0x0005DDB0, 0x00326EF0);  // 00326EEB call 0x0005DDB0
    Push(c, 0x43F00000u);  // 00326EF0 push 0x43F00000
    Push(c, 0x44200000u);  // 00326EF5 push 0x44200000
    Push(c, 0x0u);  // 00326EFA push 0x00
    Push(c, 0x0u);  // 00326EFC push 0x00
    Push(c, c.esi);  // 00326EFE push esi
    CallAt(c, 0x0005DED0, 0x00326F04);  // 00326EFF call 0x0005DED0
    Push(c, 0x0u);  // 00326F04 push 0x00
    Push(c, c.esi);  // 00326F06 push esi
    CallAt(c, 0x0005DF20, 0x00326F0C);  // 00326F07 call 0x0005DF20
    c.esp = c.esp + 0x3Cu;  // 00326F0C add esp, 0x3C
    c.edi = Pop(c);  // 00326F0F pop edi
    c.esi = Pop(c);  // 00326F10 pop esi
    c.ebx = Pop(c);  // 00326F11 pop ebx
    c.ecx = Pop(c);  // 00326F12 pop ecx
    return Ret(c);  // 00326F13 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00326970) { decomp::FE_SetupBonusWeaponsMenu(ctx); }
