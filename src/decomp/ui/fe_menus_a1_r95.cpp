// ui / fe_menus, agent 1 round 95: the dialog without saving
// Drafted by tools/decomp/draft.py from the game's listing (each line keeps the instruction it comes
// from): the same registers, pushes, frames and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// FE_ContinueWithoutSavingDialog (00334410): () the dialog that asks to go on without saving, with the functions behind its answers
void FE_ContinueWithoutSavingDialog(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x95F900u);  // 00334410 mov eax, [0x0095F900]
    Push(c, c.esi);  // 00334415 push esi
    Push(c, c.edi);  // 00334416 push edi
    Push(c, 0x1u);  // 00334417 push 0x01
    Push(c, 0x82DFEBu);  // 00334419 push 0x82DFEB
    Push(c, 0x0u);  // 0033441E push 0x00
    Push(c, 0x0u);  // 00334420 push 0x00
    Push(c, c.eax);  // 00334422 push eax
    c.eax = 0x82AD5Cu;  // 00334423 mov eax, 0x82AD5C
    CallAt(c, 0x003319E0, 0x0033442D);  // 00334428 call 0x003319E0
    c.eax = R32(0x95F900u);  // 0033442D mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 00334432 mov edx, [eax+0x0C]
    c.ecx = 0u;  // 00334435 xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 00334439 mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0033443C setnz cl
    Push(c, 0x82B0F4u);  // 0033443F push 0x82B0F4
    c.esi = R32(c.edx + c.ecx * 4);  // 00334444 mov esi, [edx+ecx*4]
    c.eax = R32(c.esi + 0x34u);  // 00334447 mov eax, [esi+0x34]
    c.ecx = R32(c.esi + 0x4u);  // 0033444A mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + c.eax * 4);  // 0033444D mov ecx, [ecx+eax*4]
    c.edx = R32(c.ecx);  // 00334450 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x30u), 0x00334455);  // 00334452 call [edx+0x30]
    c.eax = R32(c.esi + 0x34u);  // 00334455 mov eax, [esi+0x34]
    W32(c.esi + c.eax * 4 + 0x38u, 0x32D630u);  // 00334458 mov dword ptr [esi+eax*4+0x38], 0x32D630
    c.ecx = R32(c.esi + 0x34u);  // 00334460 mov ecx, [esi+0x34]
    c.edx = R32(c.esi + 0x4u);  // 00334463 mov edx, [esi+0x04]
    c.ecx = R32(c.edx + c.ecx * 4);  // 00334466 mov ecx, [edx+ecx*4]
    c.eax = R32(c.ecx);  // 00334469 mov eax, [ecx]
    Push(c, 0x0u);  // 0033446B push 0x00
    CallAt(c, R32(c.eax + 0x20u), 0x00334470);  // 0033446D call [eax+0x20]
    W32(c.esi + 0x34u, R32(c.esi + 0x34u) + 1u);  // 00334470 inc [esi+0x34]
    c.eax = R32(0x95F900u);  // 00334473 mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 00334478 mov edx, [eax+0x0C]
    c.ecx = 0u;  // 0033447B xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 0033447F mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00334482 setnz cl
    Push(c, 0x82AD48u);  // 00334485 push 0x82AD48
    c.esi = R32(c.edx + c.ecx * 4);  // 0033448A mov esi, [edx+ecx*4]
    c.eax = R32(c.esi + 0x34u);  // 0033448D mov eax, [esi+0x34]
    c.ecx = R32(c.esi + 0x4u);  // 00334490 mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + c.eax * 4);  // 00334493 mov ecx, [ecx+eax*4]
    c.edx = R32(c.ecx);  // 00334496 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x30u), 0x0033449B);  // 00334498 call [edx+0x30]
    c.eax = R32(c.esi + 0x34u);  // 0033449B mov eax, [esi+0x34]
    W32(c.esi + c.eax * 4 + 0x38u, 0x338330u);  // 0033449E mov dword ptr [esi+eax*4+0x38], 0x338330
    c.ecx = R32(c.esi + 0x34u);  // 003344A6 mov ecx, [esi+0x34]
    c.edx = R32(c.esi + 0x4u);  // 003344A9 mov edx, [esi+0x04]
    c.ecx = R32(c.edx + c.ecx * 4);  // 003344AC mov ecx, [edx+ecx*4]
    c.eax = R32(c.ecx);  // 003344AF mov eax, [ecx]
    Push(c, 0x0u);  // 003344B1 push 0x00
    CallAt(c, R32(c.eax + 0x20u), 0x003344B6);  // 003344B3 call [eax+0x20]
    W32(c.esi + 0x34u, R32(c.esi + 0x34u) + 1u);  // 003344B6 inc [esi+0x34]
    c.eax = R32(0x95F900u);  // 003344B9 mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 003344BE mov edx, [eax+0x0C]
    c.ecx = 0u;  // 003344C1 xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 003344C5 mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 003344C8 setnz cl
    SetLow8(c.eax, 0x1u);  // 003344CB mov al, 0x01
    c.edi = R32(c.edx + c.ecx * 4);  // 003344CD mov edi, [edx+ecx*4]
    CallAt(c, 0x0031F4B0, 0x003344D5);  // 003344D0 call 0x0031F4B0
    c.edi = Pop(c);  // 003344D5 pop edi
    SetLow8(c.eax, 0x1u);  // 003344D6 mov al, 0x01
    c.esi = Pop(c);  // 003344D8 pop esi
    return Ret(c);  // 003344D9 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00334410) { decomp::FE_ContinueWithoutSavingDialog(ctx); }
