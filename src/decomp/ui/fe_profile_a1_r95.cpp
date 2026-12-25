// ui / fe_profile, agent 1 round 95: two dialogs for damaged files
// Drafted by tools/decomp/draft.py from the game's listing (each line keeps the instruction it comes
// from): the same registers, pushes, frames and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// FE_CorruptSaveDialog (003336D0): () the dialog for a damaged file: its text with yes and no, and the functions behind them
void FE_CorruptSaveDialog(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x95F900u);  // 003336D0 mov eax, [0x0095F900]
    Push(c, c.esi);  // 003336D5 push esi
    Push(c, c.edi);  // 003336D6 push edi
    Push(c, 0x1u);  // 003336D7 push 0x01
    Push(c, 0x82DFEBu);  // 003336D9 push 0x82DFEB
    Push(c, 0x0u);  // 003336DE push 0x00
    Push(c, 0x0u);  // 003336E0 push 0x00
    Push(c, c.eax);  // 003336E2 push eax
    c.eax = 0x82AEF0u;  // 003336E3 mov eax, 0x82AEF0
    CallAt(c, 0x003319E0, 0x003336ED);  // 003336E8 call 0x003319E0
    c.eax = R32(0x95F900u);  // 003336ED mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 003336F2 mov edx, [eax+0x0C]
    c.ecx = 0u;  // 003336F5 xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 003336F9 mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 003336FC setnz cl
    Push(c, 0x82C8B8u);  // 003336FF push 0x82C8B8
    c.esi = R32(c.edx + c.ecx * 4);  // 00333704 mov esi, [edx+ecx*4]
    c.eax = R32(c.esi + 0x34u);  // 00333707 mov eax, [esi+0x34]
    c.ecx = R32(c.esi + 0x4u);  // 0033370A mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + c.eax * 4);  // 0033370D mov ecx, [ecx+eax*4]
    c.edx = R32(c.ecx);  // 00333710 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x30u), 0x00333715);  // 00333712 call [edx+0x30]
    c.eax = R32(c.esi + 0x34u);  // 00333715 mov eax, [esi+0x34]
    W32(c.esi + c.eax * 4 + 0x38u, 0x3335D0u);  // 00333718 mov dword ptr [esi+eax*4+0x38], 0x3335D0
    c.ecx = R32(c.esi + 0x34u);  // 00333720 mov ecx, [esi+0x34]
    c.edx = R32(c.esi + 0x4u);  // 00333723 mov edx, [esi+0x04]
    c.ecx = R32(c.edx + c.ecx * 4);  // 00333726 mov ecx, [edx+ecx*4]
    c.eax = R32(c.ecx);  // 00333729 mov eax, [ecx]
    Push(c, 0x0u);  // 0033372B push 0x00
    CallAt(c, R32(c.eax + 0x20u), 0x00333730);  // 0033372D call [eax+0x20]
    W32(c.esi + 0x34u, R32(c.esi + 0x34u) + 1u);  // 00333730 inc [esi+0x34]
    c.eax = R32(0x95F900u);  // 00333733 mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 00333738 mov edx, [eax+0x0C]
    c.ecx = 0u;  // 0033373B xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 0033373F mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00333742 setnz cl
    Push(c, 0x82C8A8u);  // 00333745 push 0x82C8A8
    c.esi = R32(c.edx + c.ecx * 4);  // 0033374A mov esi, [edx+ecx*4]
    c.eax = R32(c.esi + 0x34u);  // 0033374D mov eax, [esi+0x34]
    c.ecx = R32(c.esi + 0x4u);  // 00333750 mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + c.eax * 4);  // 00333753 mov ecx, [ecx+eax*4]
    c.edx = R32(c.ecx);  // 00333756 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x30u), 0x0033375B);  // 00333758 call [edx+0x30]
    c.eax = R32(c.esi + 0x34u);  // 0033375B mov eax, [esi+0x34]
    W32(c.esi + c.eax * 4 + 0x38u, 0x3125D0u);  // 0033375E mov dword ptr [esi+eax*4+0x38], 0x3125D0
    c.ecx = R32(c.esi + 0x34u);  // 00333766 mov ecx, [esi+0x34]
    c.edx = R32(c.esi + 0x4u);  // 00333769 mov edx, [esi+0x04]
    c.ecx = R32(c.edx + c.ecx * 4);  // 0033376C mov ecx, [edx+ecx*4]
    c.eax = R32(c.ecx);  // 0033376F mov eax, [ecx]
    Push(c, 0x0u);  // 00333771 push 0x00
    CallAt(c, R32(c.eax + 0x20u), 0x00333776);  // 00333773 call [eax+0x20]
    W32(c.esi + 0x34u, R32(c.esi + 0x34u) + 1u);  // 00333776 inc [esi+0x34]
    c.eax = R32(0x95F900u);  // 00333779 mov eax, [0x0095F900]
    c.esi = R32(c.eax + 0xCu);  // 0033377E mov esi, [eax+0x0C]
    c.edx = R32(c.eax + 0x4u);  // 00333781 mov edx, [eax+0x04]
    c.ecx = 0u;  // 00333784 xor ecx, ecx
    SetLow8(c.ecx, (c.esi != 0) ? 1u : 0u);  // 00333788 setnz cl
    c.eax = R32(c.edx + c.ecx * 4);  // 0033378B mov eax, [edx+ecx*4]
    W16(c.eax + 0x22u, uint16_t(0x1u));  // 0033378E mov word ptr [eax+0x22], 0x01
    W8(c.eax + 0x5Au, uint8_t(0x1u));  // 00333794 mov byte ptr [eax+0x5A], 0x01
    c.eax = R32(0x95F900u);  // 00333798 mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 0033379D mov edx, [eax+0x0C]
    c.ecx = 0u;  // 003337A0 xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 003337A4 mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 003337A7 setnz cl
    SetLow8(c.eax, 0x1u);  // 003337AA mov al, 0x01
    c.edi = R32(c.edx + c.ecx * 4);  // 003337AC mov edi, [edx+ecx*4]
    CallAt(c, 0x0031F4B0, 0x003337B4);  // 003337AF call 0x0031F4B0
    c.edi = Pop(c);  // 003337B4 pop edi
    SetLow8(c.eax, 0u);  // 003337B5 xor al, al
    c.esi = Pop(c);  // 003337B7 pop esi
    return Ret(c);  // 003337B8 ret
}

// FE_DeleteCorruptDialog (00334E50): () the dialog that asks to delete a damaged file, with the functions behind its answers
void FE_DeleteCorruptDialog(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x95F900u);  // 00334E50 mov eax, [0x0095F900]
    Push(c, c.esi);  // 00334E55 push esi
    Push(c, c.edi);  // 00334E56 push edi
    Push(c, 0x1u);  // 00334E57 push 0x01
    Push(c, 0x82DFEBu);  // 00334E59 push 0x82DFEB
    Push(c, 0x0u);  // 00334E5E push 0x00
    Push(c, 0x0u);  // 00334E60 push 0x00
    Push(c, c.eax);  // 00334E62 push eax
    c.eax = 0x82AEF0u;  // 00334E63 mov eax, 0x82AEF0
    CallAt(c, 0x003319E0, 0x00334E6D);  // 00334E68 call 0x003319E0
    c.eax = R32(0x95F900u);  // 00334E6D mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 00334E72 mov edx, [eax+0x0C]
    c.ecx = 0u;  // 00334E75 xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 00334E79 mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00334E7C setnz cl
    Push(c, 0x82AED4u);  // 00334E7F push 0x82AED4
    c.esi = R32(c.edx + c.ecx * 4);  // 00334E84 mov esi, [edx+ecx*4]
    c.eax = R32(c.esi + 0x34u);  // 00334E87 mov eax, [esi+0x34]
    c.ecx = R32(c.esi + 0x4u);  // 00334E8A mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + c.eax * 4);  // 00334E8D mov ecx, [ecx+eax*4]
    c.edx = R32(c.ecx);  // 00334E90 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x30u), 0x00334E95);  // 00334E92 call [edx+0x30]
    c.eax = R32(c.esi + 0x34u);  // 00334E95 mov eax, [esi+0x34]
    W32(c.esi + c.eax * 4 + 0x38u, 0x3348F0u);  // 00334E98 mov dword ptr [esi+eax*4+0x38], 0x3348F0
    c.ecx = R32(c.esi + 0x34u);  // 00334EA0 mov ecx, [esi+0x34]
    c.edx = R32(c.esi + 0x4u);  // 00334EA3 mov edx, [esi+0x04]
    c.ecx = R32(c.edx + c.ecx * 4);  // 00334EA6 mov ecx, [edx+ecx*4]
    c.eax = R32(c.ecx);  // 00334EA9 mov eax, [ecx]
    Push(c, 0x0u);  // 00334EAB push 0x00
    CallAt(c, R32(c.eax + 0x20u), 0x00334EB0);  // 00334EAD call [eax+0x20]
    W32(c.esi + 0x34u, R32(c.esi + 0x34u) + 1u);  // 00334EB0 inc [esi+0x34]
    c.eax = R32(0x95F900u);  // 00334EB3 mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 00334EB8 mov edx, [eax+0x0C]
    c.ecx = 0u;  // 00334EBB xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 00334EBF mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00334EC2 setnz cl
    Push(c, 0x82B0F4u);  // 00334EC5 push 0x82B0F4
    c.esi = R32(c.edx + c.ecx * 4);  // 00334ECA mov esi, [edx+ecx*4]
    c.eax = R32(c.esi + 0x34u);  // 00334ECD mov eax, [esi+0x34]
    c.ecx = R32(c.esi + 0x4u);  // 00334ED0 mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + c.eax * 4);  // 00334ED3 mov ecx, [ecx+eax*4]
    c.edx = R32(c.ecx);  // 00334ED6 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x30u), 0x00334EDB);  // 00334ED8 call [edx+0x30]
    c.eax = R32(c.esi + 0x34u);  // 00334EDB mov eax, [esi+0x34]
    W32(c.esi + c.eax * 4 + 0x38u, 0x31B2E0u);  // 00334EDE mov dword ptr [esi+eax*4+0x38], 0x31B2E0
    c.ecx = R32(c.esi + 0x34u);  // 00334EE6 mov ecx, [esi+0x34]
    c.edx = R32(c.esi + 0x4u);  // 00334EE9 mov edx, [esi+0x04]
    c.ecx = R32(c.edx + c.ecx * 4);  // 00334EEC mov ecx, [edx+ecx*4]
    c.eax = R32(c.ecx);  // 00334EEF mov eax, [ecx]
    Push(c, 0x0u);  // 00334EF1 push 0x00
    CallAt(c, R32(c.eax + 0x20u), 0x00334EF6);  // 00334EF3 call [eax+0x20]
    W32(c.esi + 0x34u, R32(c.esi + 0x34u) + 1u);  // 00334EF6 inc [esi+0x34]
    c.eax = R32(0x95F900u);  // 00334EF9 mov eax, [0x0095F900]
    c.esi = R32(c.eax + 0xCu);  // 00334EFE mov esi, [eax+0x0C]
    c.edx = R32(c.eax + 0x4u);  // 00334F01 mov edx, [eax+0x04]
    c.ecx = 0u;  // 00334F04 xor ecx, ecx
    SetLow8(c.ecx, (c.esi != 0) ? 1u : 0u);  // 00334F08 setnz cl
    c.eax = R32(c.edx + c.ecx * 4);  // 00334F0B mov eax, [edx+ecx*4]
    W16(c.eax + 0x22u, uint16_t(0x1u));  // 00334F0E mov word ptr [eax+0x22], 0x01
    W8(c.eax + 0x5Au, uint8_t(0x1u));  // 00334F14 mov byte ptr [eax+0x5A], 0x01
    c.eax = R32(0x95F900u);  // 00334F18 mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 00334F1D mov edx, [eax+0x0C]
    c.ecx = 0u;  // 00334F20 xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 00334F24 mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00334F27 setnz cl
    SetLow8(c.eax, 0x1u);  // 00334F2A mov al, 0x01
    c.edi = R32(c.edx + c.ecx * 4);  // 00334F2C mov edi, [edx+ecx*4]
    CallAt(c, 0x0031F4B0, 0x00334F34);  // 00334F2F call 0x0031F4B0
    c.edi = Pop(c);  // 00334F34 pop edi
    SetLow8(c.eax, 0u);  // 00334F35 xor al, al
    c.esi = Pop(c);  // 00334F37 pop esi
    return Ret(c);  // 00334F38 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(003336D0) { decomp::FE_CorruptSaveDialog(ctx); }
DECOMP_FUNC(00334E50) { decomp::FE_DeleteCorruptDialog(ctx); }
