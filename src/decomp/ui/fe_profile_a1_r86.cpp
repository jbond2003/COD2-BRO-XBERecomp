// ui / fe_profile, agent 1 round 86: the profile menu's draw, update and delete question, and the screen manager's draw,
// drafted by tools/decomp/draft.py and reviewed line by line against the
// game's listing (each line keeps the instruction it comes from): the same registers, pushes and return addresses as the
// game.
#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

// the port's hooks inside two of these functions (src/game/profiles.cpp), called where the game's code has them
bool ProfileDeleteHelp(X86Context& ctx, uint8_t* base);
bool ProfileDeleteAllowed(X86Context& ctx, uint8_t* base);

namespace decomp {
namespace {
using namespace regs;

// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }

// UIScreenMgr_Draw (00314510): (ecx the screen manager; slot 0x1C of its vtable) the back panel (0x95F47C) drawn (Panel_Draw), the overlay (+0x1C, method +0x3C) when its flag +0xF4 is set, then the current screen (+0xC in the list +4) by a jump to its draw (method +0x28)
void UIScreenMgr_Draw(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 00314510 push esi
    c.esi = R32(0x95F47Cu);  // 00314511 mov esi, [0x0095F47C]
    ua = c.esi;
    Push(c, c.edi);  // 00314519 push edi
    c.edi = c.ecx;  // 0031451A mov edi, ecx
    if (ua != 0) {  // 0031451C jz 0x00314523
        CallAt(c, 0x00310010, 0x00314523);  // 0031451E call 0x00310010
    }
    SetLow8(c.eax, uint32_t(R8(c.edi + 0xF4u)));  // 00314523 mov al, byte ptr [edi+0xF4]
    if ((c.eax & 0xFF) != 0) {  // 0031452B jz 0x00314535
        c.ecx = R32(c.edi + 0x1Cu);  // 0031452D mov ecx, [edi+0x1C]
        c.eax = R32(c.ecx);  // 00314530 mov eax, [ecx]
        CallAt(c, R32(c.eax + 0x3Cu), 0x00314535);  // 00314532 call [eax+0x3C]
    }
    c.eax = R32(c.edi + 0xCu);  // 00314535 mov eax, [edi+0x0C]
    if (int32_t(c.eax) >= 0) {  // 0031453A jl 0x0031454B
        c.edx = R32(c.edi + 0x4u);  // 0031453C mov edx, [edi+0x04]
        c.ecx = c.eax;  // 0031453F mov ecx, eax
        c.ecx = R32(c.edx + c.ecx * 4);  // 00314541 mov ecx, [edx+ecx*4]
        c.eax = R32(c.ecx);  // 00314544 mov eax, [ecx]
        c.edi = Pop(c);  // 00314546 pop edi
        c.esi = Pop(c);  // 00314547 pop esi
        return Jump(c, R32(c.eax + 0x28u));  // 00314548 jmp [eax+0x28]
    }
    c.edi = Pop(c);  // 0031454B pop edi
    c.esi = Pop(c);  // 0031454C pop esi
    return Ret(c);  // 0031454D ret
}

// ProfileMenu_Draw (0031B1B0): (ecx the menu; slot 0x28 of its vtable) in the list state (+0x48 is 1), unless 0x95F91E: the menu's panel (+0x3C), its picture (+0x40, method +0x3C) and its lines (UIMenu_Draw); the dialog (+0x58, method +0x44); the loading movie (0x95F454, unless 0x95F916) drawn with its frame's texture; and while a dialog is open (0x95F900) the loading icon
void ProfileMenu_Draw(X86Context& c) {
    uint32_t ua = 0;
    SetLow8(c.eax, uint32_t(R8(0x95F91Eu)));  // 0031B1B0 mov al, byte ptr [0x0095F91E]
    ua = (c.eax & 0xFF);
    Push(c, c.edi);  // 0031B1B7 push edi
    c.edi = c.ecx;  // 0031B1B8 mov edi, ecx
    if (ua != 0) goto loc_0031B1E5;  // 0031B1BA jnz 0x0031B1E5
    if (R32(c.edi + 0x48u) != 0x1u) goto loc_0031B1E5;  // 0031B1C0 jnz 0x0031B1E5
    Push(c, c.esi);  // 0031B1C2 push esi
    c.esi = R32(c.edi + 0x3Cu);  // 0031B1C3 mov esi, [edi+0x3C]
    if (c.esi != 0) {  // 0031B1C8 jz 0x0031B1CF
        CallAt(c, 0x00310010, 0x0031B1CF);  // 0031B1CA call 0x00310010
    }
    c.eax = R32(c.edi + 0x40u);  // 0031B1CF mov eax, [edi+0x40]
    ua = c.eax;
    c.esi = Pop(c);  // 0031B1D4 pop esi
    if (ua != 0) {  // 0031B1D5 jz 0x0031B1DE
        c.ecx = c.eax;  // 0031B1D7 mov ecx, eax
        c.eax = R32(c.ecx);  // 0031B1D9 mov eax, [ecx]
        CallAt(c, R32(c.eax + 0x3Cu), 0x0031B1DE);  // 0031B1DB call [eax+0x3C]
    }
    c.ecx = c.edi;  // 0031B1DE mov ecx, edi
    CallAt(c, 0x00314C30, 0x0031B1E5);  // 0031B1E0 call 0x00314C30
loc_0031B1E5:
    c.ecx = R32(c.edi + 0x58u);  // 0031B1E5 mov ecx, [edi+0x58]
    c.edx = R32(c.ecx);  // 0031B1E8 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x44u), 0x0031B1ED);  // 0031B1EA call [edx+0x44]
    SetLow8(c.eax, uint32_t(R8(0x95F916u)));  // 0031B1ED mov al, byte ptr [0x0095F916]
    ua = (c.eax & 0xFF);
    c.edi = Pop(c);  // 0031B1F4 pop edi
    if (ua != 0) goto loc_0031B228;  // 0031B1F5 jnz 0x0031B228
    c.ecx = R32(0x95F454u);  // 0031B1F7 mov ecx, [0x0095F454]
    if (c.ecx == 0) goto loc_0031B228;  // 0031B1FF jz 0x0031B228
    c.eax = R32(c.ecx);  // 0031B201 mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x8u), 0x0031B206);  // 0031B203 call [eax+0x08]
    CallAt(c, 0x0030FCA0, 0x0031B20B);  // 0031B206 call 0x0030FCA0
    c.ecx = R32(0x95F454u);  // 0031B20B mov ecx, [0x0095F454]
    CallAt(c, 0x000CF100, 0x0031B216);  // 0031B211 call 0x000CF100
    c.ecx = R32(0x95F458u);  // 0031B216 mov ecx, [0x0095F458]
    Push(c, c.ecx);  // 0031B21C push ecx
    W32(c.ecx + 0x60u, c.eax);  // 0031B21D mov [ecx+0x60], eax
    CallAt(c, 0x0005E270, 0x0031B225);  // 0031B220 call 0x0005E270
    c.esp = c.esp + 0x4u;  // 0031B225 add esp, 0x04
loc_0031B228:
    c.eax = R32(0x95F900u);  // 0031B228 mov eax, [0x0095F900]
    if (c.eax == 0) goto loc_0031B240;  // 0031B22F jz 0x0031B240
    c.ecx = R32(c.eax + 0xCu);  // 0031B231 mov ecx, [eax+0x0C]
    if (int32_t(c.ecx) < 0) goto loc_0031B240;  // 0031B236 jl 0x0031B240
    Push(c, 0x0u);  // 0031B238 push 0x00
    CallAt(c, 0x002960A0, 0x0031B23F);  // 0031B23A call 0x002960A0
    c.ecx = Pop(c);  // 0031B23F pop ecx
loc_0031B240:
    return Ret(c);  // 0031B240 ret
}

// ProfileMenu_AskDelete (00334A20): (ecx the menu, one stack word unused; ret 4; slot 0x68 of its vtable) on a profile's line, with no dialog open and the menu in its first mode (+0x4C is 0): the question MEM_DELETE_CONFIRM_XBOX with YES (0x334960) and NO (0x30D130), NO chosen
void ProfileMenu_AskDelete(X86Context& c) {
    uint32_t ua = 0;
    c.edx = R32(0x95F900u);  // 00334A20 mov edx, [0x0095F900]
    c.eax = R32(c.edx + 0xCu);  // 00334A26 mov eax, [edx+0x0C]
    if (int32_t(c.eax) >= 0) goto loc_00334AC7;  // 00334A2B jnl 0x00334AC7
    // 00334A31: the port's hook (config/game.toml): true goes on in the other modes too
    if (!ProfileDeleteAllowed(c, kernel::g_base)) {
        c.eax = R32(c.ecx + 0x4Cu);  // 00334A31 mov eax, [ecx+0x4C]
        if (c.eax != 0) goto loc_00334AC7;  // 00334A36 jnz 0x00334AC7
    }
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + 0x22u)))));  // 00334A3C movsx eax, word ptr [ecx+0x22]
    c.eax = c.eax + 0x9u;  // 00334A40 add eax, 0x09
    c.eax = c.eax + c.eax * 2;  // 00334A43 lea eax, [eax+eax*2]
    if (uint32_t(R8(c.ecx + c.eax * 4)) != 0x0u) goto loc_00334AC7;  // 00334A4A jnz 0x00334AC7
    Push(c, c.edi);  // 00334A4C push edi
    Push(c, 0x1u);  // 00334A4D push 0x01
    Push(c, 0x82DFEBu);  // 00334A4F push 0x82DFEB
    Push(c, 0x0u);  // 00334A54 push 0x00
    Push(c, 0x0u);  // 00334A56 push 0x00
    Push(c, c.edx);  // 00334A58 push edx
    c.eax = 0x82ADDCu;  // 00334A59 mov eax, 0x82ADDC
    CallAt(c, 0x003319E0, 0x00334A63);  // 00334A5E call 0x003319E0
    c.eax = R32(0x95F900u);  // 00334A63 mov eax, [0x0095F900]
    Push(c, 0x334960u);  // 00334A68 push 0x334960
    Push(c, 0x82C8B8u);  // 00334A6D push 0x82C8B8
    CallAt(c, 0x00012320, 0x00334A77);  // 00334A72 call 0x00012320
    c.eax = R32(0x95F900u);  // 00334A77 mov eax, [0x0095F900]
    Push(c, 0x30D130u);  // 00334A7C push 0x30D130
    Push(c, 0x82C8A8u);  // 00334A81 push 0x82C8A8
    CallAt(c, 0x00012320, 0x00334A8B);  // 00334A86 call 0x00012320
    c.eax = R32(0x95F900u);  // 00334A8B mov eax, [0x0095F900]
    c.edi = R32(c.eax + 0xCu);  // 00334A90 mov edi, [eax+0x0C]
    c.edx = R32(c.eax + 0x4u);  // 00334A93 mov edx, [eax+0x04]
    c.ecx = 0u;  // 00334A96 xor ecx, ecx
    SetLow8(c.ecx, (c.edi != 0) ? 1u : 0u);  // 00334A9A setnz cl
    c.eax = R32(c.edx + c.ecx * 4);  // 00334A9D mov eax, [edx+ecx*4]
    W16(c.eax + 0x22u, uint16_t(0x1u));  // 00334AA0 mov word ptr [eax+0x22], 0x01
    W8(c.eax + 0x5Au, uint8_t(0x1u));  // 00334AA6 mov byte ptr [eax+0x5A], 0x01
    c.eax = R32(0x95F900u);  // 00334AAA mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 00334AAF mov edx, [eax+0x0C]
    c.ecx = 0u;  // 00334AB2 xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 00334AB6 mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00334AB9 setnz cl
    SetLow8(c.eax, 0x1u);  // 00334ABC mov al, 0x01
    c.edi = R32(c.edx + c.ecx * 4);  // 00334ABE mov edi, [edx+ecx*4]
    CallAt(c, 0x0031F4B0, 0x00334AC6);  // 00334AC1 call 0x0031F4B0
    c.edi = Pop(c);  // 00334AC6 pop edi
loc_00334AC7:
    return Ret(c, 0x4);  // 00334AC7 ret 0x04
}

// ProfileMenu_Update (0033A640): (ecx the menu, stack the frame's time; ret 4; slot 0x30 of its vtable) the loading pump and the storage devices polled, the help bar's text by the chosen line, the end of a profile read handled half a second after it ends (ProfileMenu_OnProfilesRead), a save error shown (+0x95), a menu step taken (+0x96: the storage check, or method +0x40), then the menu's own update (UIMenu_Update) unless 0x95F91E
void ProfileMenu_Update(X86Context& c) {
    uint32_t ua = 0;
    double da = 0, db = 0;
    Push(c, c.esi);  // 0033A640 push esi
    c.esi = c.ecx;  // 0033A641 mov esi, ecx
    CallAt(c, 0x00331FB0, 0x0033A648);  // 0033A643 call 0x00331FB0
    CallAt(c, 0x000D24A0, 0x0033A64D);  // 0033A648 call 0x000D24A0
    // 0033A64D: the port's hook (config/game.toml): true shows the delete line in the other modes too
    if (!ProfileDeleteHelp(c, kernel::g_base)) {
        c.eax = R32(c.esi + 0x4Cu);  // 0033A64D mov eax, [esi+0x4C]
        if (c.eax != 0) {  // 0033A652 jz 0x0033A65B
            Push(c, 0x82C37Cu);  // 0033A654 push 0x82C37C
            goto loc_0033A67F;  // 0033A659 jmp 0x0033A67F
        }
    }
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 0033A65B movsx eax, word ptr [esi+0x22]
    c.eax = c.eax + 0x9u;  // 0033A65F add eax, 0x09
    c.ecx = c.eax + c.eax * 2;  // 0033A662 lea ecx, [eax+eax*2]
    if (uint32_t(R8(c.esi + c.ecx * 4)) == 0x1u) {  // 0033A669 jnz 0x0033A67A
        c.ecx = R32(c.esi + 0x40u);  // 0033A66B mov ecx, [esi+0x40]
        c.edx = R32(c.ecx);  // 0033A66E mov edx, [ecx]
        Push(c, 0x82C37Cu);  // 0033A670 push 0x82C37C
        CallAt(c, R32(c.edx + 0x6Cu), 0x0033A678);  // 0033A675 call [edx+0x6C]
        goto loc_0033A687;  // 0033A678 jmp 0x0033A687
    }
    Push(c, 0x82B10Cu);  // 0033A67A push 0x82B10C
loc_0033A67F:
    c.ecx = R32(c.esi + 0x40u);  // 0033A67F mov ecx, [esi+0x40]
    c.eax = R32(c.ecx);  // 0033A682 mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x6Cu), 0x0033A687);  // 0033A684 call [eax+0x6C]
loc_0033A687:
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x95u)));  // 0033A687 mov al, byte ptr [esi+0x95]
    if ((c.eax & 0xFF) != 0) goto loc_0033A6C7;  // 0033A68F jnz 0x0033A6C7
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x96u)));  // 0033A691 mov al, byte ptr [esi+0x96]
    if ((c.eax & 0xFF) != 0) goto loc_0033A6C7;  // 0033A699 jnz 0x0033A6C7
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x97u)));  // 0033A69B mov al, byte ptr [esi+0x97]
    if ((c.eax & 0xFF) == 0) goto loc_0033A6CE;  // 0033A6A3 jz 0x0033A6CE
    x87_push(c, double(F(0x8DDAA8u)));  // 0033A6A5 fld [0x008DDAA8]
    x87_push(c, double(F(c.esi + 0x98u)));  // 0033A6AB fld [esi+0x98]
    { uint32_t ea = (uint32_t)(0x83ECB0u); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint64_t>(ea)))); }  // 0033A6B1 fadd [0x0083ECB0]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0033A6B7 fxch st1
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0033A6B9 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0033A6BB fstp st0
    if (!(da > db)) goto loc_0033A6CE;  // 0033A6BD jbe 0x0033A6CE
    Push(c, c.esi);  // 0033A6BF push esi
    CallAt(c, 0x0033A2A0, 0x0033A6C5);  // 0033A6C0 call 0x0033A2A0
    goto loc_0033A6CE;  // 0033A6C5 jmp 0x0033A6CE
loc_0033A6C7:
    W8(c.esi + 0x97u, uint8_t(0x0u));  // 0033A6C7 mov byte ptr [esi+0x97], 0x00
loc_0033A6CE:
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x95u)));  // 0033A6CE mov al, byte ptr [esi+0x95]
    if ((c.eax & 0xFF) != 0) {  // 0033A6D6 jz 0x0033A6E6
        c.eax = c.esi;  // 0033A6D8 mov eax, esi
        W8(c.esi + 0x95u, uint8_t(0x0u));  // 0033A6DA mov byte ptr [esi+0x95], 0x00
        CallAt(c, 0x00334CA0, 0x0033A6E6);  // 0033A6E1 call 0x00334CA0
    }
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x96u)));  // 0033A6E6 mov al, byte ptr [esi+0x96]
    if ((c.eax & 0xFF) == 0) goto loc_0033A733;  // 0033A6EE jz 0x0033A733
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x37u)));  // 0033A6F0 mov al, byte ptr [esi+0x37]
    ua = (c.eax & 0xFF);
    W8(c.esi + 0x96u, uint8_t(0x0u));  // 0033A6F5 mov byte ptr [esi+0x96], 0x00
    if (ua != 0) goto loc_0033A72C;  // 0033A6FC jnz 0x0033A72C
    c.eax = R32(c.esi + 0x48u);  // 0033A6FE mov eax, [esi+0x48]
    if (c.eax == 0x1u) goto loc_0033A72C;  // 0033A704 jz 0x0033A72C
    if (c.eax == 0x2u) {  // 0033A709 jnz 0x0033A712
        CallAt(c, 0x00338960, 0x0033A710);  // 0033A70B call 0x00338960
        goto loc_0033A733;  // 0033A710 jmp 0x0033A733
    }
    c.eax = R32(c.esi + 0x4Cu);  // 0033A712 mov eax, [esi+0x4C]
    if (c.eax == 0) goto loc_0033A723;  // 0033A717 jz 0x0033A723
    if (c.eax == 0x2u) goto loc_0033A723;  // 0033A71C jz 0x0033A723
    if (c.eax != 0x1u) goto loc_0033A733;  // 0033A721 jnz 0x0033A733
loc_0033A723:
    c.edx = R32(c.esi);  // 0033A723 mov edx, [esi]
    c.ecx = c.esi;  // 0033A725 mov ecx, esi
    CallAt(c, R32(c.edx + 0x40u), 0x0033A72A);  // 0033A727 call [edx+0x40]
    goto loc_0033A733;  // 0033A72A jmp 0x0033A733
loc_0033A72C:
    c.eax = R32(c.esi);  // 0033A72C mov eax, [esi]
    c.ecx = c.esi;  // 0033A72E mov ecx, esi
    CallAt(c, R32(c.eax + 0x40u), 0x0033A733);  // 0033A730 call [eax+0x40]
loc_0033A733:
    SetLow8(c.eax, uint32_t(R8(0x95F91Eu)));  // 0033A733 mov al, byte ptr [0x0095F91E]
    if ((c.eax & 0xFF) == 0) {  // 0033A73A jnz 0x0033A748
        c.ecx = R32(c.esp + 0x8u);  // 0033A73C mov ecx, [esp+0x08]
        Push(c, c.ecx);  // 0033A740 push ecx
        c.ecx = c.esi;  // 0033A741 mov ecx, esi
        CallAt(c, 0x00314BA0, 0x0033A748);  // 0033A743 call 0x00314BA0
    }
    c.esi = Pop(c);  // 0033A748 pop esi
    return Ret(c, 0x4);  // 0033A749 ret 0x04
}
}  // namespace
}  // namespace decomp

DECOMP_FUNC(00314510) { decomp::UIScreenMgr_Draw(ctx); }
DECOMP_FUNC(0031B1B0) { decomp::ProfileMenu_Draw(ctx); }
DECOMP_FUNC(00334A20) { decomp::ProfileMenu_AskDelete(ctx); }
DECOMP_FUNC(0033A640) { decomp::ProfileMenu_Update(ctx); }
