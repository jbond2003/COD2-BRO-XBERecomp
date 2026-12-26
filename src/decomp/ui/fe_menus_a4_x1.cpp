// ui/fe_menus: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// MissionSuccessFailMenu_SetFailedText (0030CFD0)
// the mission failed screen's texts: +0x40 the failed text, then a jmp to +0x44's text set with the caller's argument
void MissionSuccessFailMenu_SetFailedText(X86Context& c) {
    c.ecx = R32(c.esi + 0x40u);  // 0030CFD0 mov ecx, [esi+0x40]
    c.eax = R32(c.ecx);  // 0030CFD3 mov eax, [ecx]
    Push(c, 0x82AD18u);  // 0030CFD5 push 0x82AD18
    CallAt(c, R32(c.eax + 0x6Cu), 0x0030CFDD);  // 0030CFDA call [eax+0x6C]
    c.ecx = R32(c.esi + 0x44u);  // 0030CFDD mov ecx, [esi+0x44]
    c.edx = R32(c.ecx);  // 0030CFE0 mov edx, [ecx]
    return Jump(c, R32(c.edx + 0x6Cu));  // 0030CFE2 jmp [edx+0x6C]
}

// LoadMenu_ClearElements (0030DE20)
// a loading screen's elements hidden (alpha 0 through +0x7c, ebx the menu): its mission pictures from +0x48, its
// chapter pictures, then its text (+0x78) blanked. eax the last call's
void LoadMenu_ClearElements(X86Context& c) {
    Push(c, c.esi);  // 0030DE20 push esi
    Push(c, c.edi);  // 0030DE21 push edi
    c.esi = c.ebx + 0x48u;  // 0030DE22 lea esi, [ebx+0x48]
    c.edi = 0x13u;  // 0030DE25 mov edi, 0x13
    // 0030DE2A lea ebx, [ebx] (filler)
loc_0030DE30:
    c.ecx = R32(c.esi);  // 0030DE30 mov ecx, [esi]
    c.eax = R32(c.ecx);  // 0030DE32 mov eax, [ecx]
    Push(c, 0x0u);  // 0030DE34 push 0x00
    CallAt(c, R32(c.eax + 0x7Cu), 0x0030DE39);  // 0030DE36 call [eax+0x7C]
    c.esi = c.esi + 0x4u;  // 0030DE39 add esi, 0x04
    c.edi = c.edi - 1u;  // 0030DE3C dec edi
    if (c.edi != 0) goto loc_0030DE30;  // 0030DE3D jnz 0x0030DE30
    c.esi = c.ebx + 0x98u;  // 0030DE3F lea esi, [ebx+0x98]
    c.edi = 0x3u;  // 0030DE45 mov edi, 0x03
    // 0030DE4A lea ebx, [ebx] (filler)
loc_0030DE50:
    c.ecx = R32(c.esi);  // 0030DE50 mov ecx, [esi]
    c.edx = R32(c.ecx);  // 0030DE52 mov edx, [ecx]
    Push(c, 0x0u);  // 0030DE54 push 0x00
    CallAt(c, R32(c.edx + 0x7Cu), 0x0030DE59);  // 0030DE56 call [edx+0x7C]
    c.esi = c.esi + 0x4u;  // 0030DE59 add esi, 0x04
    c.edi = c.edi - 1u;  // 0030DE5C dec edi
    if (c.edi != 0) goto loc_0030DE50;  // 0030DE5D jnz 0x0030DE50
    c.ecx = R32(c.ebx + 0xA8u);  // 0030DE5F mov ecx, [ebx+0xA8]
    c.eax = R32(c.ecx);  // 0030DE65 mov eax, [ecx]
    Push(c, 0x82DFEBu);  // 0030DE67 push 0x82DFEB
    CallAt(c, R32(c.eax + 0x78u), 0x0030DE6F);  // 0030DE6C call [eax+0x78]
    c.edi = Pop(c);  // 0030DE6F pop edi
    c.esi = Pop(c);  // 0030DE70 pop esi
    return Ret(c);  // 0030DE71 ret
}

// LoadMenu_ClearElements_0030DE90 (0030DE90)
// a loading screen's elements hidden (alpha 0 through +0x7c, ebx the menu): its mission pictures from +0x48, its
// chapter pictures, then its text (+0x78) blanked. eax the last call's
void LoadMenu_ClearElements_0030DE90(X86Context& c) {
    Push(c, c.esi);  // 0030DE90 push esi
    Push(c, c.edi);  // 0030DE91 push edi
    c.esi = c.ebx + 0x48u;  // 0030DE92 lea esi, [ebx+0x48]
    c.edi = 0x30u;  // 0030DE95 mov edi, 0x30
    // 0030DE9A lea ebx, [ebx] (filler)
loc_0030DEA0:
    c.ecx = R32(c.esi);  // 0030DEA0 mov ecx, [esi]
    c.eax = R32(c.ecx);  // 0030DEA2 mov eax, [ecx]
    Push(c, 0x0u);  // 0030DEA4 push 0x00
    CallAt(c, R32(c.eax + 0x7Cu), 0x0030DEA9);  // 0030DEA6 call [eax+0x7C]
    c.esi = c.esi + 0x4u;  // 0030DEA9 add esi, 0x04
    c.edi = c.edi - 1u;  // 0030DEAC dec edi
    if (c.edi != 0) goto loc_0030DEA0;  // 0030DEAD jnz 0x0030DEA0
    c.esi = c.ebx + 0x10Cu;  // 0030DEAF lea esi, [ebx+0x10C]
    c.edi = 0x5u;  // 0030DEB5 mov edi, 0x05
    // 0030DEBA lea ebx, [ebx] (filler)
loc_0030DEC0:
    c.ecx = R32(c.esi);  // 0030DEC0 mov ecx, [esi]
    c.edx = R32(c.ecx);  // 0030DEC2 mov edx, [ecx]
    Push(c, 0x0u);  // 0030DEC4 push 0x00
    CallAt(c, R32(c.edx + 0x7Cu), 0x0030DEC9);  // 0030DEC6 call [edx+0x7C]
    c.esi = c.esi + 0x4u;  // 0030DEC9 add esi, 0x04
    c.edi = c.edi - 1u;  // 0030DECC dec edi
    if (c.edi != 0) goto loc_0030DEC0;  // 0030DECD jnz 0x0030DEC0
    c.ecx = R32(c.ebx + 0x124u);  // 0030DECF mov ecx, [ebx+0x124]
    c.eax = R32(c.ecx);  // 0030DED5 mov eax, [ecx]
    Push(c, 0x82DFEBu);  // 0030DED7 push 0x82DFEB
    CallAt(c, R32(c.eax + 0x78u), 0x0030DEDF);  // 0030DEDC call [eax+0x78]
    c.edi = Pop(c);  // 0030DEDF pop edi
    c.esi = Pop(c);  // 0030DEE0 pop esi
    return Ret(c);  // 0030DEE1 ret
}

// LoadMenu_ClearElements_0030DF00 (0030DF00)
// a loading screen's elements hidden (alpha 0 through +0x7c, ebx the menu): its mission pictures from +0x48, its
// chapter pictures, then its text (+0x78) blanked. eax the last call's
void LoadMenu_ClearElements_0030DF00(X86Context& c) {
    Push(c, c.esi);  // 0030DF00 push esi
    Push(c, c.edi);  // 0030DF01 push edi
    c.esi = c.ebx + 0x48u;  // 0030DF02 lea esi, [ebx+0x48]
    c.edi = 0x2Au;  // 0030DF05 mov edi, 0x2A
    // 0030DF0A lea ebx, [ebx] (filler)
loc_0030DF10:
    c.ecx = R32(c.esi);  // 0030DF10 mov ecx, [esi]
    c.eax = R32(c.ecx);  // 0030DF12 mov eax, [ecx]
    Push(c, 0x0u);  // 0030DF14 push 0x00
    CallAt(c, R32(c.eax + 0x7Cu), 0x0030DF19);  // 0030DF16 call [eax+0x7C]
    c.esi = c.esi + 0x4u;  // 0030DF19 add esi, 0x04
    c.edi = c.edi - 1u;  // 0030DF1C dec edi
    if (c.edi != 0) goto loc_0030DF10;  // 0030DF1D jnz 0x0030DF10
    c.esi = c.ebx + 0xF4u;  // 0030DF1F lea esi, [ebx+0xF4]
    c.edi = 0x5u;  // 0030DF25 mov edi, 0x05
    // 0030DF2A lea ebx, [ebx] (filler)
loc_0030DF30:
    c.ecx = R32(c.esi);  // 0030DF30 mov ecx, [esi]
    c.edx = R32(c.ecx);  // 0030DF32 mov edx, [ecx]
    Push(c, 0x0u);  // 0030DF34 push 0x00
    CallAt(c, R32(c.edx + 0x7Cu), 0x0030DF39);  // 0030DF36 call [edx+0x7C]
    c.esi = c.esi + 0x4u;  // 0030DF39 add esi, 0x04
    c.edi = c.edi - 1u;  // 0030DF3C dec edi
    if (c.edi != 0) goto loc_0030DF30;  // 0030DF3D jnz 0x0030DF30
    c.ecx = R32(c.ebx + 0x10Cu);  // 0030DF3F mov ecx, [ebx+0x10C]
    c.eax = R32(c.ecx);  // 0030DF45 mov eax, [ecx]
    Push(c, 0x82DFEBu);  // 0030DF47 push 0x82DFEB
    CallAt(c, R32(c.eax + 0x78u), 0x0030DF4F);  // 0030DF4C call [eax+0x78]
    c.edi = Pop(c);  // 0030DF4F pop edi
    c.esi = Pop(c);  // 0030DF50 pop esi
    return Ret(c);  // 0030DF51 ret
}

// MissionSuccessFailMenu_ShowRetryDialog (00334070)
// MissionSuccessFailMenu_ShowRetryDialog: the mission end screen's question. In the reload mode (0x8dd1cf) "quit?"
// with YES reloading; else, when the menu (on the stack) has no checkpoint (+0x58), "save and quit?" with YES
// reloading the checkpoint and NO reloading; else "quit?" with YES reloading. YES the default
void MissionSuccessFailMenu_ShowRetryDialog(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    SetLow8(c.eax, uint32_t(R8(0x8DD1CFu)));  // 00334070 mov al, byte ptr [0x008DD1CF]
    Push(c, c.ebx);  // 00334075 push ebx
    Push(c, c.esi);  // 00334076 push esi
    Push(c, c.edi);  // 00334077 push edi
    c.ebx = 0x1u;  // 00334078 mov ebx, 0x01
    ua = (c.eax & 0xFF); ub = (c.ebx & 0xFF);
    Push(c, c.ebx);  // 0033407F push ebx
    Push(c, 0x82DFEBu);  // 00334080 push 0x82DFEB
    Push(c, 0x0u);  // 00334085 push 0x00
    Push(c, 0x0u);  // 00334087 push 0x00
    if (ua == ub) {  // 00334089 jnz 0x0033412D
        c.eax = R32(0x95F900u);  // 0033408F mov eax, [0x0095F900]
        Push(c, c.eax);  // 00334094 push eax
        c.eax = 0x82C8C8u;  // 00334095 mov eax, 0x82C8C8
        CallAt(c, 0x003319E0, 0x0033409F);  // 0033409A call 0x003319E0
        c.eax = R32(0x95F900u);  // 0033409F mov eax, [0x0095F900]
        c.edx = R32(c.eax + 0xCu);  // 003340A4 mov edx, [eax+0x0C]
        c.ecx = 0u;  // 003340A7 xor ecx, ecx
        ua = c.edx;
        c.edx = R32(c.eax + 0x4u);  // 003340AB mov edx, [eax+0x04]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 003340AE setnz cl
        Push(c, 0x82C8B8u);  // 003340B1 push 0x82C8B8
        c.esi = R32(c.edx + c.ecx * 4);  // 003340B6 mov esi, [edx+ecx*4]
        c.eax = R32(c.esi + 0x34u);  // 003340B9 mov eax, [esi+0x34]
        c.ecx = R32(c.esi + 0x4u);  // 003340BC mov ecx, [esi+0x04]
        c.ecx = R32(c.ecx + c.eax * 4);  // 003340BF mov ecx, [ecx+eax*4]
        c.edx = R32(c.ecx);  // 003340C2 mov edx, [ecx]
        CallAt(c, R32(c.edx + 0x30u), 0x003340C7);  // 003340C4 call [edx+0x30]
        c.eax = R32(c.esi + 0x34u);  // 003340C7 mov eax, [esi+0x34]
        W32(c.esi + c.eax * 4 + 0x38u, 0x32D340u);  // 003340CA mov dword ptr [esi+eax*4+0x38], 0x32D340
        c.ecx = R32(c.esi + 0x34u);  // 003340D2 mov ecx, [esi+0x34]
        c.edx = R32(c.esi + 0x4u);  // 003340D5 mov edx, [esi+0x04]
        c.ecx = R32(c.edx + c.ecx * 4);  // 003340D8 mov ecx, [edx+ecx*4]
        c.eax = R32(c.ecx);  // 003340DB mov eax, [ecx]
        Push(c, 0x0u);  // 003340DD push 0x00
        CallAt(c, R32(c.eax + 0x20u), 0x003340E2);  // 003340DF call [eax+0x20]
        W32(c.esi + 0x34u, R32(c.esi + 0x34u) + 1u);  // 003340E2 inc [esi+0x34]
        c.eax = R32(0x95F900u);  // 003340E5 mov eax, [0x0095F900]
        c.edx = R32(c.eax + 0xCu);  // 003340EA mov edx, [eax+0x0C]
        c.ecx = 0u;  // 003340ED xor ecx, ecx
        ua = c.edx;
        c.edx = R32(c.eax + 0x4u);  // 003340F1 mov edx, [eax+0x04]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 003340F4 setnz cl
        Push(c, 0x82C8A8u);  // 003340F7 push 0x82C8A8
        c.esi = R32(c.edx + c.ecx * 4);  // 003340FC mov esi, [edx+ecx*4]
        c.eax = R32(c.esi + 0x34u);  // 003340FF mov eax, [esi+0x34]
        c.ecx = R32(c.esi + 0x4u);  // 00334102 mov ecx, [esi+0x04]
        c.ecx = R32(c.ecx + c.eax * 4);  // 00334105 mov ecx, [ecx+eax*4]
        c.edx = R32(c.ecx);  // 00334108 mov edx, [ecx]
        CallAt(c, R32(c.edx + 0x30u), 0x0033410D);  // 0033410A call [edx+0x30]
        c.eax = R32(c.esi + 0x34u);  // 0033410D mov eax, [esi+0x34]
        W32(c.esi + c.eax * 4 + 0x38u, 0x30CF90u);  // 00334110 mov dword ptr [esi+eax*4+0x38], 0x30CF90
        c.ecx = R32(c.esi + 0x34u);  // 00334118 mov ecx, [esi+0x34]
        c.edx = R32(c.esi + 0x4u);  // 0033411B mov edx, [esi+0x04]
        c.ecx = R32(c.edx + c.ecx * 4);  // 0033411E mov ecx, [edx+ecx*4]
        c.eax = R32(c.ecx);  // 00334121 mov eax, [ecx]
        Push(c, 0x0u);  // 00334123 push 0x00
        CallAt(c, R32(c.eax + 0x20u), 0x00334128);  // 00334125 call [eax+0x20]
        W32(c.esi + 0x34u, R32(c.esi + 0x34u) + 1u);  // 00334128 inc [esi+0x34]
        goto loc_0033419D;  // 0033412B jmp 0x0033419D
    }
    c.eax = R32(c.esp + 0x20u);  // 0033412D mov eax, [esp+0x20]
    c.ecx = R32(c.eax + 0x58u);  // 00334131 mov ecx, [eax+0x58]
    if (c.ecx == 0) {  // 00334136 jnz 0x00334164
        c.ecx = R32(0x95F900u);  // 00334138 mov ecx, [0x0095F900]
        Push(c, c.ecx);  // 0033413E push ecx
        c.eax = 0x82ABCCu;  // 0033413F mov eax, 0x82ABCC
        CallAt(c, 0x003319E0, 0x00334149);  // 00334144 call 0x003319E0
        c.eax = R32(0x95F900u);  // 00334149 mov eax, [0x0095F900]
        Push(c, 0x3307A0u);  // 0033414E push 0x3307A0
        Push(c, 0x82C8B8u);  // 00334153 push 0x82C8B8
        CallAt(c, 0x00012320, 0x0033415D);  // 00334158 call 0x00012320
        Push(c, 0x32D340u);  // 0033415D push 0x32D340
        goto loc_0033418E;  // 00334162 jmp 0x0033418E
    }
    c.edx = R32(0x95F900u);  // 00334164 mov edx, [0x0095F900]
    Push(c, c.edx);  // 0033416A push edx
    c.eax = 0x82C8C8u;  // 0033416B mov eax, 0x82C8C8
    CallAt(c, 0x003319E0, 0x00334175);  // 00334170 call 0x003319E0
    c.eax = R32(0x95F900u);  // 00334175 mov eax, [0x0095F900]
    Push(c, 0x32D340u);  // 0033417A push 0x32D340
    Push(c, 0x82C8B8u);  // 0033417F push 0x82C8B8
    CallAt(c, 0x00012320, 0x00334189);  // 00334184 call 0x00012320
    Push(c, 0x30CF90u);  // 00334189 push 0x30CF90
loc_0033418E:
    c.eax = R32(0x95F900u);  // 0033418E mov eax, [0x0095F900]
    Push(c, 0x82C8A8u);  // 00334193 push 0x82C8A8
    CallAt(c, 0x00012320, 0x0033419D);  // 00334198 call 0x00012320
loc_0033419D:
    c.eax = R32(0x95F900u);  // 0033419D mov eax, [0x0095F900]
    c.esi = R32(c.eax + 0xCu);  // 003341A2 mov esi, [eax+0x0C]
    c.edx = R32(c.eax + 0x4u);  // 003341A5 mov edx, [eax+0x04]
    c.ecx = 0u;  // 003341A8 xor ecx, ecx
    SetLow8(c.ecx, (c.esi != 0) ? 1u : 0u);  // 003341AC setnz cl
    c.eax = R32(c.edx + c.ecx * 4);  // 003341AF mov eax, [edx+ecx*4]
    W8(c.eax + 0x5Au, uint8_t((c.ebx & 0xFF)));  // 003341B2 mov byte ptr [eax+0x5A], bl
    W16(c.eax + 0x22u, uint16_t((c.ebx & 0xFFFF)));  // 003341B5 mov word ptr [eax+0x22], bx
    c.eax = R32(0x95F900u);  // 003341B9 mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 003341BE mov edx, [eax+0x0C]
    c.ecx = 0u;  // 003341C1 xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 003341C5 mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 003341C8 setnz cl
    SetLow8(c.eax, (c.ebx & 0xFF));  // 003341CB mov al, bl
    c.edi = R32(c.edx + c.ecx * 4);  // 003341CD mov edi, [edx+ecx*4]
    CallAt(c, 0x0031F4B0, 0x003341D5);  // 003341D0 call 0x0031F4B0
    c.edi = Pop(c);  // 003341D5 pop edi
    c.esi = Pop(c);  // 003341D6 pop esi
    c.ebx = Pop(c);  // 003341D7 pop ebx
    return Ret(c, 0x4);  // 003341D8 ret 0x04
}

// PauseMenu_ShowRestartDialog (00336490)
void PauseMenu_ShowRestartDialog(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x95F900u);  // 00336490 mov eax, [0x0095F900]
    Push(c, c.esi);  // 00336495 push esi
    Push(c, c.edi);  // 00336496 push edi
    Push(c, 0x1u);  // 00336497 push 0x01
    Push(c, 0x82DFEBu);  // 00336499 push 0x82DFEB
    Push(c, 0x0u);  // 0033649E push 0x00
    Push(c, 0x0u);  // 003364A0 push 0x00
    Push(c, c.eax);  // 003364A2 push eax
    c.eax = 0x82C880u;  // 003364A3 mov eax, 0x82C880
    CallAt(c, 0x003319E0, 0x003364AD);  // 003364A8 call 0x003319E0
    c.eax = R32(0x95F900u);  // 003364AD mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 003364B2 mov edx, [eax+0x0C]
    c.ecx = 0u;  // 003364B5 xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 003364B9 mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 003364BC setnz cl
    Push(c, 0x82C8B8u);  // 003364BF push 0x82C8B8
    c.esi = R32(c.edx + c.ecx * 4);  // 003364C4 mov esi, [edx+ecx*4]
    c.eax = R32(c.esi + 0x34u);  // 003364C7 mov eax, [esi+0x34]
    c.ecx = R32(c.esi + 0x4u);  // 003364CA mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + c.eax * 4);  // 003364CD mov ecx, [ecx+eax*4]
    c.edx = R32(c.ecx);  // 003364D0 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x30u), 0x003364D5);  // 003364D2 call [edx+0x30]
    c.eax = R32(c.esi + 0x34u);  // 003364D5 mov eax, [esi+0x34]
    W32(c.esi + c.eax * 4 + 0x38u, 0x32DC70u);  // 003364D8 mov dword ptr [esi+eax*4+0x38], 0x32DC70
    c.ecx = R32(c.esi + 0x34u);  // 003364E0 mov ecx, [esi+0x34]
    c.edx = R32(c.esi + 0x4u);  // 003364E3 mov edx, [esi+0x04]
    c.ecx = R32(c.edx + c.ecx * 4);  // 003364E6 mov ecx, [edx+ecx*4]
    c.eax = R32(c.ecx);  // 003364E9 mov eax, [ecx]
    Push(c, 0x0u);  // 003364EB push 0x00
    CallAt(c, R32(c.eax + 0x20u), 0x003364F0);  // 003364ED call [eax+0x20]
    W32(c.esi + 0x34u, R32(c.esi + 0x34u) + 1u);  // 003364F0 inc [esi+0x34]
    c.eax = R32(0x95F900u);  // 003364F3 mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 003364F8 mov edx, [eax+0x0C]
    c.ecx = 0u;  // 003364FB xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 003364FF mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00336502 setnz cl
    Push(c, 0x82C8A8u);  // 00336505 push 0x82C8A8
    c.esi = R32(c.edx + c.ecx * 4);  // 0033650A mov esi, [edx+ecx*4]
    c.eax = R32(c.esi + 0x34u);  // 0033650D mov eax, [esi+0x34]
    c.ecx = R32(c.esi + 0x4u);  // 00336510 mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + c.eax * 4);  // 00336513 mov ecx, [ecx+eax*4]
    c.edx = R32(c.ecx);  // 00336516 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x30u), 0x0033651B);  // 00336518 call [edx+0x30]
    c.eax = R32(c.esi + 0x34u);  // 0033651B mov eax, [esi+0x34]
    W32(c.esi + c.eax * 4 + 0x38u, 0x30E6A0u);  // 0033651E mov dword ptr [esi+eax*4+0x38], 0x30E6A0
    c.ecx = R32(c.esi + 0x34u);  // 00336526 mov ecx, [esi+0x34]
    c.edx = R32(c.esi + 0x4u);  // 00336529 mov edx, [esi+0x04]
    c.ecx = R32(c.edx + c.ecx * 4);  // 0033652C mov ecx, [edx+ecx*4]
    c.eax = R32(c.ecx);  // 0033652F mov eax, [ecx]
    Push(c, 0x0u);  // 00336531 push 0x00
    CallAt(c, R32(c.eax + 0x20u), 0x00336536);  // 00336533 call [eax+0x20]
    W32(c.esi + 0x34u, R32(c.esi + 0x34u) + 1u);  // 00336536 inc [esi+0x34]
    c.eax = R32(0x95F900u);  // 00336539 mov eax, [0x0095F900]
    c.esi = R32(c.eax + 0xCu);  // 0033653E mov esi, [eax+0x0C]
    c.edx = R32(c.eax + 0x4u);  // 00336541 mov edx, [eax+0x04]
    c.ecx = 0u;  // 00336544 xor ecx, ecx
    SetLow8(c.ecx, (c.esi != 0) ? 1u : 0u);  // 00336548 setnz cl
    c.eax = R32(c.edx + c.ecx * 4);  // 0033654B mov eax, [edx+ecx*4]
    W16(c.eax + 0x22u, uint16_t(0x1u));  // 0033654E mov word ptr [eax+0x22], 0x01
    W8(c.eax + 0x5Au, uint8_t(0x1u));  // 00336554 mov byte ptr [eax+0x5A], 0x01
    c.eax = R32(0x95F900u);  // 00336558 mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 0033655D mov edx, [eax+0x0C]
    c.ecx = 0u;  // 00336560 xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 00336564 mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00336567 setnz cl
    SetLow8(c.eax, 0x1u);  // 0033656A mov al, 0x01
    c.edi = R32(c.edx + c.ecx * 4);  // 0033656C mov edi, [edx+ecx*4]
    CallAt(c, 0x0031F4B0, 0x00336574);  // 0033656F call 0x0031F4B0
    c.edi = Pop(c);  // 00336574 pop edi
    c.esi = Pop(c);  // 00336575 pop esi
    return Ret(c);  // 00336576 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0030CFD0) { decomp::exact::MissionSuccessFailMenu_SetFailedText(ctx); }
DECOMP_FUNC(0030DE20) { decomp::exact::LoadMenu_ClearElements(ctx); }
DECOMP_FUNC(0030DE90) { decomp::exact::LoadMenu_ClearElements_0030DE90(ctx); }
DECOMP_FUNC(0030DF00) { decomp::exact::LoadMenu_ClearElements_0030DF00(ctx); }
DECOMP_FUNC(00334070) { decomp::exact::MissionSuccessFailMenu_ShowRetryDialog(ctx); }
DECOMP_FUNC(00336490) { decomp::exact::PauseMenu_ShowRestartDialog(ctx); }
