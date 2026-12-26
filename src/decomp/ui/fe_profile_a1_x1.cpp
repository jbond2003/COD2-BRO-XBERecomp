// ui/fe_profile: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// AutosaveMenu_SelectSlot (00337F00)
// AutosaveMenu_SelectSlot: when the save device has room (0x333e20) the slot taken (the profile's +0x11ec and the
// menu's +0x4c); with no device trouble (+0x36, +0x37) the save started (0x3334b0), else the overwrite dialog shown,
// its two buttons given their handlers and the first button selected and highlighted
void AutosaveMenu_SelectSlot(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 00337F00 push esi
    Push(c, c.edi);  // 00337F01 push edi
    c.edi = c.eax;  // 00337F02 mov edi, eax
    c.esi = c.ecx;  // 00337F04 mov esi, ecx
    CallAt(c, 0x00333E20, 0x00337F0B);  // 00337F06 call 0x00333E20
    if ((c.eax & 0xFF) == 0) goto loc_00337FBE;  // 00337F0D jz 0x00337FBE
    c.eax = R32(0x95F480u);  // 00337F13 mov eax, [0x0095F480]
    W32(c.eax + 0x11ECu, c.edi);  // 00337F18 mov [eax+0x11EC], edi
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x36u)));  // 00337F1E mov al, byte ptr [esi+0x36]
    ua = (c.eax & 0xFF);
    W32(c.esi + 0x4Cu, c.edi);  // 00337F23 mov [esi+0x4C], edi
    if (ua != 0) goto loc_00337F3B;  // 00337F26 jnz 0x00337F3B
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x37u)));  // 00337F28 mov al, byte ptr [esi+0x37]
    if ((c.eax & 0xFF) != 0) goto loc_00337F3B;  // 00337F2D jnz 0x00337F3B
    W8(c.esi + 0x50u, uint8_t(0x0u));  // 00337F2F mov byte ptr [esi+0x50], 0x00
    CallAt(c, 0x003334B0, 0x00337F38);  // 00337F33 call 0x003334B0
    c.edi = Pop(c);  // 00337F38 pop edi
    c.esi = Pop(c);  // 00337F39 pop esi
    return Ret(c);  // 00337F3A ret
loc_00337F3B:
    Push(c, 0x1u);  // 00337F3B push 0x01
    Push(c, 0x82DFEBu);  // 00337F3D push 0x82DFEB
    Push(c, 0x0u);  // 00337F42 push 0x00
    W8(c.esi + 0x50u, uint8_t(0x1u));  // 00337F44 mov byte ptr [esi+0x50], 0x01
    c.ecx = R32(0x95F900u);  // 00337F48 mov ecx, [0x0095F900]
    Push(c, 0x0u);  // 00337F4E push 0x00
    Push(c, c.ecx);  // 00337F50 push ecx
    c.eax = 0x82AE6Cu;  // 00337F51 mov eax, 0x82AE6C
    CallAt(c, 0x003319E0, 0x00337F5B);  // 00337F56 call 0x003319E0
    c.eax = R32(0x95F900u);  // 00337F5B mov eax, [0x0095F900]
    Push(c, 0x3335A0u);  // 00337F60 push 0x3335A0
    Push(c, 0x82C8B8u);  // 00337F65 push 0x82C8B8
    CallAt(c, 0x00012320, 0x00337F6F);  // 00337F6A call 0x00012320
    c.eax = R32(0x95F900u);  // 00337F6F mov eax, [0x0095F900]
    Push(c, 0x3125D0u);  // 00337F74 push 0x3125D0
    Push(c, 0x82C8A8u);  // 00337F79 push 0x82C8A8
    CallAt(c, 0x00012320, 0x00337F83);  // 00337F7E call 0x00012320
    c.eax = R32(0x95F900u);  // 00337F83 mov eax, [0x0095F900]
    c.esi = R32(c.eax + 0xCu);  // 00337F88 mov esi, [eax+0x0C]
    c.eax = R32(c.eax + 0x4u);  // 00337F8B mov eax, [eax+0x04]
    c.edx = 0u;  // 00337F8E xor edx, edx
    SetLow8(c.edx, (c.esi != 0) ? 1u : 0u);  // 00337F92 setnz dl
    c.ecx = 0u;  // 00337F95 xor ecx, ecx
    c.eax = R32(c.eax + c.edx * 4);  // 00337F97 mov eax, [eax+edx*4]
    W16(c.eax + 0x22u, uint16_t(0x1u));  // 00337F9A mov word ptr [eax+0x22], 0x01
    W8(c.eax + 0x5Au, uint8_t(0x1u));  // 00337FA0 mov byte ptr [eax+0x5A], 0x01
    c.eax = R32(0x95F900u);  // 00337FA4 mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 00337FA9 mov edx, [eax+0x0C]
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 00337FAE mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00337FB1 setnz cl
    SetLow8(c.eax, 0x1u);  // 00337FB4 mov al, 0x01
    c.edi = R32(c.edx + c.ecx * 4);  // 00337FB6 mov edi, [edx+ecx*4]
    CallAt(c, 0x0031F4B0, 0x00337FBE);  // 00337FB9 call 0x0031F4B0
loc_00337FBE:
    c.edi = Pop(c);  // 00337FBE pop edi
    c.esi = Pop(c);  // 00337FBF pop esi
    return Ret(c);  // 00337FC0 ret
}

// AutosaveMenu_Update (00338040)
// AutosaveMenu_Update (thiscall; the time on the stack, ret 4): the storage polled (0xd24a0); a pending "no memory
// unit" warning (+0x84) shown; a pending storage check (+0x85) done: closed (+0x40) once a result is shown (+0x38)
// or in state 1, checked again in state 2, else closed when the mode (+0x48) is 0 or 2. Then, unless the front end
// is paused (0x95f91e), the menu's own update (UIMenu_Update)
void AutosaveMenu_Update(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 00338040 push esi
    c.esi = c.ecx;  // 00338041 mov esi, ecx
    CallAt(c, 0x000D24A0, 0x00338048);  // 00338043 call 0x000D24A0
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x84u)));  // 00338048 mov al, byte ptr [esi+0x84]
    if ((c.eax & 0xFF) != 0) {  // 00338050 jz 0x00338060
        c.eax = c.esi;  // 00338052 mov eax, esi
        W8(c.esi + 0x84u, uint8_t(0x0u));  // 00338054 mov byte ptr [esi+0x84], 0x00
        CallAt(c, 0x00333640, 0x00338060);  // 0033805B call 0x00333640
    }
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x85u)));  // 00338060 mov al, byte ptr [esi+0x85]
    if ((c.eax & 0xFF) == 0) goto loc_003380A8;  // 00338068 jz 0x003380A8
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x38u)));  // 0033806A mov al, byte ptr [esi+0x38]
    ua = (c.eax & 0xFF);
    W8(c.esi + 0x85u, uint8_t(0x0u));  // 0033806F mov byte ptr [esi+0x85], 0x00
    if (ua != 0) goto loc_003380A1;  // 00338076 jnz 0x003380A1
    c.eax = R32(c.esi + 0x44u);  // 00338078 mov eax, [esi+0x44]
    if (c.eax == 0x1u) goto loc_003380A1;  // 0033807E jz 0x003380A1
    if (c.eax == 0x2u) {  // 00338083 jnz 0x0033808C
        CallAt(c, 0x00333EE0, 0x0033808A);  // 00338085 call 0x00333EE0
        goto loc_003380A8;  // 0033808A jmp 0x003380A8
    }
    c.eax = R32(c.esi + 0x48u);  // 0033808C mov eax, [esi+0x48]
    if (c.eax != 0) {  // 00338091 jz 0x00338098
        if (c.eax != 0x2u) goto loc_003380A8;  // 00338096 jnz 0x003380A8
    }
    c.eax = R32(c.esi);  // 00338098 mov eax, [esi]
    c.ecx = c.esi;  // 0033809A mov ecx, esi
    CallAt(c, R32(c.eax + 0x40u), 0x0033809F);  // 0033809C call [eax+0x40]
    goto loc_003380A8;  // 0033809F jmp 0x003380A8
loc_003380A1:
    c.edx = R32(c.esi);  // 003380A1 mov edx, [esi]
    c.ecx = c.esi;  // 003380A3 mov ecx, esi
    CallAt(c, R32(c.edx + 0x40u), 0x003380A8);  // 003380A5 call [edx+0x40]
loc_003380A8:
    SetLow8(c.eax, uint32_t(R8(0x95F91Eu)));  // 003380A8 mov al, byte ptr [0x0095F91E]
    if ((c.eax & 0xFF) == 0) {  // 003380AF jnz 0x003380BD
        c.eax = R32(c.esp + 0x8u);  // 003380B1 mov eax, [esp+0x08]
        Push(c, c.eax);  // 003380B5 push eax
        c.ecx = c.esi;  // 003380B6 mov ecx, esi
        CallAt(c, 0x00314BA0, 0x003380BD);  // 003380B8 call 0x00314BA0
    }
    c.esi = Pop(c);  // 003380BD pop esi
    return Ret(c, 0x4);  // 003380BE ret 0x04
}

// AutosaveMenu_ShowFormatSuccessDialog (00338100)
void AutosaveMenu_ShowFormatSuccessDialog(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x95F900u);  // 00338100 mov eax, [0x0095F900]
    Push(c, c.esi);  // 00338105 push esi
    Push(c, c.edi);  // 00338106 push edi
    Push(c, 0x1u);  // 00338107 push 0x01
    Push(c, 0x82DFEBu);  // 00338109 push 0x82DFEB
    Push(c, 0x0u);  // 0033810E push 0x00
    Push(c, 0x0u);  // 00338110 push 0x00
    Push(c, c.eax);  // 00338112 push eax
    c.eax = 0x82AFC8u;  // 00338113 mov eax, 0x82AFC8
    CallAt(c, 0x003319E0, 0x0033811D);  // 00338118 call 0x003319E0
    c.eax = R32(0x95F900u);  // 0033811D mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 00338122 mov edx, [eax+0x0C]
    c.ecx = 0u;  // 00338125 xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 00338129 mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0033812C setnz cl
    Push(c, 0x82B0B0u);  // 0033812F push 0x82B0B0
    c.esi = R32(c.edx + c.ecx * 4);  // 00338134 mov esi, [edx+ecx*4]
    c.eax = R32(c.esi + 0x34u);  // 00338137 mov eax, [esi+0x34]
    c.ecx = R32(c.esi + 0x4u);  // 0033813A mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + c.eax * 4);  // 0033813D mov ecx, [ecx+eax*4]
    c.edx = R32(c.ecx);  // 00338140 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x30u), 0x00338145);  // 00338142 call [edx+0x30]
    c.eax = R32(c.esi + 0x34u);  // 00338145 mov eax, [esi+0x34]
    W32(c.esi + c.eax * 4 + 0x38u, 0x3380D0u);  // 00338148 mov dword ptr [esi+eax*4+0x38], 0x3380D0
    c.ecx = R32(c.esi + 0x34u);  // 00338150 mov ecx, [esi+0x34]
    c.edx = R32(c.esi + 0x4u);  // 00338153 mov edx, [esi+0x04]
    c.ecx = R32(c.edx + c.ecx * 4);  // 00338156 mov ecx, [edx+ecx*4]
    c.eax = R32(c.ecx);  // 00338159 mov eax, [ecx]
    Push(c, 0x0u);  // 0033815B push 0x00
    CallAt(c, R32(c.eax + 0x20u), 0x00338160);  // 0033815D call [eax+0x20]
    W32(c.esi + 0x34u, R32(c.esi + 0x34u) + 1u);  // 00338160 inc [esi+0x34]
    c.eax = R32(0x95F900u);  // 00338163 mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 00338168 mov edx, [eax+0x0C]
    c.ecx = 0u;  // 0033816B xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 0033816F mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00338172 setnz cl
    SetLow8(c.eax, 0x1u);  // 00338175 mov al, 0x01
    c.edi = R32(c.edx + c.ecx * 4);  // 00338177 mov edi, [edx+ecx*4]
    CallAt(c, 0x0031F4B0, 0x0033817F);  // 0033817A call 0x0031F4B0
    c.edi = Pop(c);  // 0033817F pop edi
    c.esi = Pop(c);  // 00338180 pop esi
    return Ret(c);  // 00338181 ret
}

// AutosaveMenu_OnProfilesRead (003381C0)
// AutosaveMenu_OnProfilesRead (ebx the autosave menu): after a pending save (+0x51, cleared) the save of the slot
// +0x4c goes on (0x337f00, a jump: eax the slot, ecx the menu); else the slots looked at (0x8d50dd set, +0x36 cleared):
// a used slot with a name gives its name (+0x5c - 8) and its time (0x30cd70, +0x5c - 4) and is not free (+0x5c 0;
// 0x95fd14 from 0x8ddaa8), the autosave slot 0x8dce40 marked changed (+0x36, its id +0x38c kept in 0x8dcf14) when
// autosaving (0x8dcf10); a used slot without a name is freed; a free slot gets +0x5c 1; when autosaving with every slot
// free the id is cleared and +0x36 set. Then the texts redone (0x30ccb0), the dialogs refreshed (0x31f6e0) and the front
// end's save screen told (+0x44 1), or when autosaving told 2 and the save of the slot 0x8dce40 goes on (a jump)
void AutosaveMenu_OnProfilesRead(X86Context& c) {
    uint32_t ua = 0;
    SetLow8(c.eax, uint32_t(R8(c.ebx + 0x51u)));  // 003381C0 mov al, byte ptr [ebx+0x51]
    if ((c.eax & 0xFF) != 0) {  // 003381C5 jz 0x003381D5
        c.eax = R32(c.ebx + 0x4Cu);  // 003381C7 mov eax, [ebx+0x4C]
        W8(c.ebx + 0x51u, uint8_t(0x0u));  // 003381CA mov byte ptr [ebx+0x51], 0x00
        c.ecx = c.ebx;  // 003381CE mov ecx, ebx
        return Jump(c, 0x00337F00);  // 003381D0 jmp 0x00337F00
    }
    c.ecx = R32(0x95F480u);  // 003381D5 mov ecx, [0x0095F480]
    Push(c, c.ebp);  // 003381DB push ebp
    Push(c, c.esi);  // 003381DC push esi
    Push(c, c.edi);  // 003381DD push edi
    c.esi = 0u;  // 003381DE xor esi, esi
    W8(0x8D50DDu, uint8_t(0x1u));  // 003381E0 mov byte ptr [0x008D50DD], 0x01
    W8(c.ebx + 0x36u, uint8_t(0x0u));  // 003381E7 mov byte ptr [ebx+0x36], 0x00
    c.ebp = 0u;  // 003381EB xor ebp, ebp
    c.edi = c.ebx + 0x5Cu;  // 003381ED lea edi, [ebx+0x5C]
loc_003381F0:
    SetLow8(c.eax, uint32_t(R8(c.ecx + c.esi * 1 + 0x11E7u)));  // 003381F0 mov al, byte ptr [ecx+esi*1+0x11E7]
    if ((c.eax & 0xFF) != 0) {  // 003381F9 jz 0x00338219
        SetLow8(c.edx, uint32_t(R8(c.ecx + c.ebp * 1 + 0x2A8u)));  // 003381FB mov dl, byte ptr [ecx+ebp*1+0x2A8]
        ua = (c.edx & 0xFF);
        c.eax = c.ecx + c.ebp * 1 + 0x2A8u;  // 00338204 lea eax, [ecx+ebp*1+0x2A8]
        if (ua != 0) goto loc_00338290;  // 0033820B jnz 0x00338290
        W8(c.ecx + c.esi * 1 + 0x11E7u, uint8_t(0x0u));  // 00338211 mov byte ptr [ecx+esi*1+0x11E7], 0x00
    }
    W8(c.edi, uint8_t(0x1u));  // 00338219 mov byte ptr [edi], 0x01
loc_0033821C:
    c.ebp = c.ebp + 0x3CCu;  // 0033821C add ebp, 0x3CC
    c.esi = c.esi + 1u;  // 00338222 inc esi
    c.edi = c.edi + 0xCu;  // 00338223 add edi, 0x0C
    if (int32_t(c.ebp) < int32_t(0xF30u)) goto loc_003381F0;  // 0033822C jl 0x003381F0
    SetLow8(c.eax, uint32_t(R8(0x8DCF10u)));  // 0033822E mov al, byte ptr [0x008DCF10]
    if ((c.eax & 0xFF) == 0) goto loc_00338260;  // 00338235 jz 0x00338260
    SetLow8(c.edx, 0x1u);  // 00338237 mov dl, 0x01
    c.eax = c.ebx + 0x5Cu;  // 00338239 lea eax, [ebx+0x5C]
    c.ecx = 0x4u;  // 0033823C mov ecx, 0x04
loc_00338241:
    if (uint32_t(R8(c.eax)) == 0x0u) {  // 00338244 jnz 0x00338248
        SetLow8(c.edx, 0u);  // 00338246 xor dl, dl
    }
    c.eax = c.eax + 0xCu;  // 00338248 add eax, 0x0C
    c.ecx = c.ecx - 1u;  // 0033824B dec ecx
    if (c.ecx != 0) goto loc_00338241;  // 0033824C jnz 0x00338241
    if ((c.edx & 0xFF) == 0) goto loc_00338260;  // 00338250 jz 0x00338260
    W32(0x8DCF14u, 0x0u);  // 00338252 mov dword ptr [0x008DCF14], 0x00
    W8(c.ebx + 0x36u, uint8_t(0x1u));  // 0033825C mov byte ptr [ebx+0x36], 0x01
loc_00338260:
    c.esi = c.ebx;  // 00338260 mov esi, ebx
    CallAt(c, 0x0030CCB0, 0x00338267);  // 00338262 call 0x0030CCB0
    c.eax = R32(0x95F900u);  // 00338267 mov eax, [0x0095F900]
    CallAt(c, 0x0031F6E0, 0x00338271);  // 0033826C call 0x0031F6E0
    SetLow8(c.eax, uint32_t(R8(0x8DCF10u)));  // 00338271 mov al, byte ptr [0x008DCF10]
    c.edi = Pop(c);  // 00338276 pop edi
    ua = (c.eax & 0xFF);
    c.eax = R32(0x95F8FCu);  // 00338279 mov eax, [0x0095F8FC]
    c.ecx = R32(c.eax + 0x4u);  // 0033827E mov ecx, [eax+0x04]
    c.edx = R32(c.ecx + 0x1Cu);  // 00338281 mov edx, [ecx+0x1C]
    c.esi = Pop(c);  // 00338284 pop esi
    c.ebp = Pop(c);  // 00338285 pop ebp
    if (ua != 0) goto loc_003382E4;  // 00338286 jnz 0x003382E4
    W32(c.edx + 0x44u, 0x1u);  // 00338288 mov dword ptr [edx+0x44], 0x01
    return Ret(c);  // 0033828F ret
loc_00338290:
    SetLow8(c.edx, uint32_t(R8(0x8DCF10u)));  // 00338290 mov dl, byte ptr [0x008DCF10]
    if ((c.edx & 0xFF) == 0) goto loc_003382BB;  // 00338298 jz 0x003382BB
    if (c.esi != R32(0x8DCE40u)) goto loc_003382BB;  // 003382A0 jnz 0x003382BB
    c.ecx = R32(c.ecx + c.ebp * 1 + 0x38Cu);  // 003382A2 mov ecx, [ecx+ebp*1+0x38C]
    if (c.ecx == R32(0x8DCF14u)) goto loc_003382BB;  // 003382AF jz 0x003382BB
    W32(0x8DCF14u, c.ecx);  // 003382B1 mov [0x008DCF14], ecx
    W8(c.ebx + 0x36u, uint8_t(0x1u));  // 003382B7 mov byte ptr [ebx+0x36], 0x01
loc_003382BB:
    W32(c.edi - 0x8u, c.eax);  // 003382BB mov [edi-0x08], eax
    CallAt(c, 0x0030CD70, 0x003382C3);  // 003382BE call 0x0030CD70
    c.ecx = R32(0x95F480u);  // 003382C3 mov ecx, [0x0095F480]
    W32(c.edi - 0x4u, c.eax);  // 003382C9 mov [edi-0x04], eax
    W8(c.edi, uint8_t(0x0u));  // 003382CC mov byte ptr [edi], 0x00
    LoadSS(c, 0, R32(0x8DDAA8u));  // 003382CF movss xmm0, dword ptr [0x008DDAA8]
    W32(0x95FD14u, c.xmm[0].u[0]);  // 003382D7 movss [0x0095FD14], xmm0
    goto loc_0033821C;  // 003382DF jmp 0x0033821C
loc_003382E4:
    W32(c.edx + 0x44u, 0x2u);  // 003382E4 mov dword ptr [edx+0x44], 0x02
    c.eax = R32(0x8DCE40u);  // 003382EB mov eax, [0x008DCE40]
    c.ecx = c.ebx;  // 003382F0 mov ecx, ebx
    return Jump(c, 0x00337F00);  // 003382F2 jmp 0x00337F00
}

// ProfileMenu_ShowFormatSuccessDialog (003388F0)
// ProfileMenu_ShowFormatSuccessDialog: "format succeeded" without buttons, closed by itself: its timer (+0x54) from
// 0x83eba8 and its timeout handler (+0x48) 0x3388c0
void ProfileMenu_ShowFormatSuccessDialog(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x95F900u);  // 003388F0 mov eax, [0x0095F900]
    Push(c, c.edi);  // 003388F5 push edi
    Push(c, 0x1u);  // 003388F6 push 0x01
    Push(c, 0x82DFEBu);  // 003388F8 push 0x82DFEB
    Push(c, 0x0u);  // 003388FD push 0x00
    Push(c, 0x0u);  // 003388FF push 0x00
    Push(c, c.eax);  // 00338901 push eax
    c.eax = 0x82AFC8u;  // 00338902 mov eax, 0x82AFC8
    CallAt(c, 0x003319E0, 0x0033890C);  // 00338907 call 0x003319E0
    c.eax = R32(0x95F900u);  // 0033890C mov eax, [0x0095F900]
    c.edi = R32(c.eax + 0xCu);  // 00338911 mov edi, [eax+0x0C]
    c.edx = R32(c.eax + 0x4u);  // 00338914 mov edx, [eax+0x04]
    LoadSS(c, 0, R32(0x83EBA8u));  // 00338917 movss xmm0, dword ptr [0x0083EBA8]
    c.ecx = 0u;  // 0033891F xor ecx, ecx
    SetLow8(c.ecx, (c.edi != 0) ? 1u : 0u);  // 00338923 setnz cl
    c.eax = R32(c.edx + c.ecx * 4);  // 00338926 mov eax, [edx+ecx*4]
    W32(c.eax + 0x54u, c.xmm[0].u[0]);  // 00338929 movss [eax+0x54], xmm0
    W32(c.eax + 0x48u, 0x3388C0u);  // 0033892E mov dword ptr [eax+0x48], 0x3388C0
    c.eax = R32(0x95F900u);  // 00338935 mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 0033893A mov edx, [eax+0x0C]
    c.ecx = 0u;  // 0033893D xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 00338941 mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00338944 setnz cl
    SetLow8(c.eax, 0x1u);  // 00338947 mov al, 0x01
    c.edi = R32(c.edx + c.ecx * 4);  // 00338949 mov edi, [edx+ecx*4]
    CallAt(c, 0x0031F4B0, 0x00338951);  // 0033894C call 0x0031F4B0
    c.edi = Pop(c);  // 00338951 pop edi
    return Ret(c);  // 00338952 ret
}

// CreateProfileMenu_Finish (00338B70)
// CreateProfileMenu_Finish: the typed name (+0x198, length +0x1ac) stripped of trailing blanks and copied to the
// profile name 0x8dce30 (16 bytes), the keyboard closed (0x316320), the background movie opened (no flag check
// here); then the screen manager closed with 1 when the profile was made from the in-game menu (0x8dd1cf) or the
// screen asked so once (+0x34), else the dialog state set to 3 and the menu's owner closed with 15
void CreateProfileMenu_Finish(X86Context& c) {
    c.eax = R32(c.esi + 0x1ACu);  // 00338B70 mov eax, [esi+0x1AC]
    c.eax = c.eax - 1u;  // 00338B76 dec eax
    if (int32_t(c.eax) <= 0) goto loc_00338B96;  // 00338B79 jle 0x00338B96
    SetLow8(c.ecx, 0x20u);  // 00338B7B mov cl, 0x20
    // 00338B7D lea ecx, [ecx] (filler)
loc_00338B80:
    if (uint32_t(R8(c.esi + c.eax * 1 + 0x198u)) != (c.ecx & 0xFF)) goto loc_00338B96;  // 00338B87 jnz 0x00338B96
    W8(c.esi + c.eax * 1 + 0x198u, uint8_t(0x0u));  // 00338B89 mov byte ptr [esi+eax*1+0x198], 0x00
    c.eax = c.eax - 1u;  // 00338B91 dec eax
    if (int32_t(c.eax) > 0) goto loc_00338B80;  // 00338B94 jnle 0x00338B80
loc_00338B96:
    c.eax = 0u;  // 00338B96 xor eax, eax
    goto loc_00338BA0;  // 00338B98 jmp 0x00338BA0
loc_00338BA0:
    SetLow8(c.ecx, uint32_t(R8(c.esi + c.eax * 1 + 0x198u)));  // 00338BA0 mov cl, byte ptr [esi+eax*1+0x198]
    W8(c.eax + 0x8DCE30u, uint8_t((c.ecx & 0xFF)));  // 00338BA7 mov byte ptr [eax+0x8DCE30], cl
    c.eax = c.eax + 1u;  // 00338BAD inc eax
    if (int32_t(c.eax) < int32_t(0x10u)) goto loc_00338BA0;  // 00338BB1 jl 0x00338BA0
    Push(c, 0x0u);  // 00338BB3 push 0x00
    CallAt(c, 0x00316320, 0x00338BBA);  // 00338BB5 call 0x00316320
    Push(c, 0x82CACCu);  // 00338BBA push 0x82CACC
    CallAt(c, 0x00332030, 0x00338BC4);  // 00338BBF call 0x00332030
    c.esp = c.esp + 0x8u;  // 00338BC4 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 00338BC9 jz 0x00338BEF
        c.edx = R32(0x95F458u);  // 00338BCB mov edx, [0x0095F458]
        Push(c, 0x43F00000u);  // 00338BD1 push 0x43F00000
        Push(c, 0x44200000u);  // 00338BD6 push 0x44200000
        Push(c, 0x0u);  // 00338BDB push 0x00
        Push(c, 0x0u);  // 00338BDD push 0x00
        Push(c, c.edx);  // 00338BDF push edx
        CallAt(c, 0x0005DED0, 0x00338BE5);  // 00338BE0 call 0x0005DED0
        c.esp = c.esp + 0x14u;  // 00338BE5 add esp, 0x14
        W8(0x95F91Au, uint8_t(0x1u));  // 00338BE8 mov byte ptr [0x0095F91A], 0x01
    }
    if (uint32_t(R8(0x8DD1CFu)) == 0x1u) {  // 00338BF6 jnz 0x00338C06
        c.ecx = R32(0x95F8F8u);  // 00338BF8 mov ecx, [0x0095F8F8]
        c.eax = R32(c.ecx);  // 00338BFE mov eax, [ecx]
        Push(c, 0x1u);  // 00338C00 push 0x01
        CallAt(c, R32(c.eax + 0xCu), 0x00338C05);  // 00338C02 call [eax+0x0C]
        return Ret(c);  // 00338C05 ret
    }
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x34u)));  // 00338C06 mov al, byte ptr [esi+0x34]
    if ((c.eax & 0xFF) != 0) {  // 00338C0B jz 0x00338C1F
        W8(c.esi + 0x34u, uint8_t(0x0u));  // 00338C0D mov byte ptr [esi+0x34], 0x00
        c.ecx = R32(0x95F8F8u);  // 00338C11 mov ecx, [0x0095F8F8]
        c.edx = R32(c.ecx);  // 00338C17 mov edx, [ecx]
        Push(c, 0x1u);  // 00338C19 push 0x01
        CallAt(c, R32(c.edx + 0xCu), 0x00338C1E);  // 00338C1B call [edx+0x0C]
        return Ret(c);  // 00338C1E ret
    }
    c.eax = R32(0x95F8F8u);  // 00338C1F mov eax, [0x0095F8F8]
    c.ecx = R32(c.eax + 0x4u);  // 00338C24 mov ecx, [eax+0x04]
    c.edx = R32(c.ecx + 0x3Cu);  // 00338C27 mov edx, [ecx+0x3C]
    W32(c.edx + 0x4Cu, 0x3u);  // 00338C2A mov dword ptr [edx+0x4C], 0x03
    c.ecx = R32(c.esi + 0x8u);  // 00338C31 mov ecx, [esi+0x08]
    c.eax = R32(c.ecx);  // 00338C34 mov eax, [ecx]
    Push(c, 0xFu);  // 00338C36 push 0x0F
    CallAt(c, R32(c.eax + 0xCu), 0x00338C3B);  // 00338C38 call [eax+0x0C]
    return Ret(c);  // 00338C3B ret
}

// CreateProfileMenu_HandleSelect (00338C40)
// CreateProfileMenu_HandleSelect: the type sound played; a key below 0x24 typed (0x325980, the key in ebx), else
// 0x24 to 0x27 through the game's jump table: backspace, the case switched, the name finished
void CreateProfileMenu_HandleSelect(X86Context& c) {
    Push(c, c.esi);  // 00338C40 push esi
    c.esi = c.ecx;  // 00338C41 mov esi, ecx
    CallAt(c, 0x0032D660, 0x00338C48);  // 00338C43 call 0x0032D660
    c.eax = R32(c.esp + 0x8u);  // 00338C48 mov eax, [esp+0x08]
    if (int32_t(c.eax) <= int32_t(0x23u)) goto loc_00338C60;  // 00338C4F jle 0x00338C60
    c.ecx = c.eax - 0x24u;  // 00338C51 lea ecx, [eax-0x24]
    if (c.ecx > 0x3u) goto loc_00338C80;  // 00338C57 jnbe 0x00338C80
    switch (R32(c.ecx * 4 + 0x338C84u)) {  // 00338C59 jmp [ecx*4+0x338C84]
    case 0x338C69u: goto loc_00338C69;
    case 0x338C72u: goto loc_00338C72;
    case 0x338C60u: goto loc_00338C60;
    case 0x338C7Bu: goto loc_00338C7B;
    default: return Jump(c, R32(c.ecx * 4 + 0x338C84u));
    }
loc_00338C60:
    CallAt(c, 0x00325980, 0x00338C65);  // 00338C60 call 0x00325980
    c.esi = Pop(c);  // 00338C65 pop esi
    return Ret(c, 0x4);  // 00338C66 ret 0x04
loc_00338C69:
    CallAt(c, 0x003258C0, 0x00338C6E);  // 00338C69 call 0x003258C0
    c.esi = Pop(c);  // 00338C6E pop esi
    return Ret(c, 0x4);  // 00338C6F ret 0x04
loc_00338C72:
    CallAt(c, 0x0030D4C0, 0x00338C77);  // 00338C72 call 0x0030D4C0
    c.esi = Pop(c);  // 00338C77 pop esi
    return Ret(c, 0x4);  // 00338C78 ret 0x04
loc_00338C7B:
    CallAt(c, 0x00338B70, 0x00338C80);  // 00338C7B call 0x00338B70
loc_00338C80:
    c.esi = Pop(c);  // 00338C80 pop esi
    return Ret(c, 0x4);  // 00338C81 ret 0x04
}

// AutosaveMenu_ShowDeleteSuccessDialog (00339C70)
// the menu in eax
void AutosaveMenu_ShowDeleteSuccessDialog(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 00339C70 push esi
    Push(c, c.edi);  // 00339C71 push edi
    Push(c, 0x1u);  // 00339C72 push 0x01
    Push(c, 0x82DFEBu);  // 00339C74 push 0x82DFEB
    Push(c, 0x0u);  // 00339C79 push 0x00
    W8(c.eax + 0x39u, uint8_t(0x0u));  // 00339C7B mov byte ptr [eax+0x39], 0x00
    c.ecx = R32(0x95F900u);  // 00339C7F mov ecx, [0x0095F900]
    Push(c, 0x0u);  // 00339C85 push 0x00
    Push(c, c.ecx);  // 00339C87 push ecx
    c.eax = 0x82AFACu;  // 00339C88 mov eax, 0x82AFAC
    CallAt(c, 0x003319E0, 0x00339C92);  // 00339C8D call 0x003319E0
    c.eax = R32(0x95F900u);  // 00339C92 mov eax, [0x0095F900]
    c.esi = R32(c.eax + 0xCu);  // 00339C97 mov esi, [eax+0x0C]
    c.eax = R32(c.eax + 0x4u);  // 00339C9A mov eax, [eax+0x04]
    c.edx = 0u;  // 00339C9D xor edx, edx
    SetLow8(c.edx, (c.esi != 0) ? 1u : 0u);  // 00339CA1 setnz dl
    Push(c, 0x82B0B0u);  // 00339CA4 push 0x82B0B0
    c.esi = R32(c.eax + c.edx * 4);  // 00339CA9 mov esi, [eax+edx*4]
    c.ecx = R32(c.esi + 0x34u);  // 00339CAC mov ecx, [esi+0x34]
    c.edx = R32(c.esi + 0x4u);  // 00339CAF mov edx, [esi+0x04]
    c.ecx = R32(c.edx + c.ecx * 4);  // 00339CB2 mov ecx, [edx+ecx*4]
    c.eax = R32(c.ecx);  // 00339CB5 mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x30u), 0x00339CBA);  // 00339CB7 call [eax+0x30]
    c.ecx = R32(c.esi + 0x34u);  // 00339CBA mov ecx, [esi+0x34]
    W32(c.esi + c.ecx * 4 + 0x38u, 0x338300u);  // 00339CBD mov dword ptr [esi+ecx*4+0x38], 0x338300
    c.edx = R32(c.esi + 0x34u);  // 00339CC5 mov edx, [esi+0x34]
    c.eax = R32(c.esi + 0x4u);  // 00339CC8 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + c.edx * 4);  // 00339CCB mov ecx, [eax+edx*4]
    c.edx = R32(c.ecx);  // 00339CCE mov edx, [ecx]
    Push(c, 0x0u);  // 00339CD0 push 0x00
    CallAt(c, R32(c.edx + 0x20u), 0x00339CD5);  // 00339CD2 call [edx+0x20]
    W32(c.esi + 0x34u, R32(c.esi + 0x34u) + 1u);  // 00339CD5 inc [esi+0x34]
    c.eax = R32(0x95F900u);  // 00339CD8 mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 00339CDD mov edx, [eax+0x0C]
    c.ecx = 0u;  // 00339CE0 xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 00339CE4 mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00339CE7 setnz cl
    SetLow8(c.eax, 0x1u);  // 00339CEA mov al, 0x01
    c.edi = R32(c.edx + c.ecx * 4);  // 00339CEC mov edi, [edx+ecx*4]
    CallAt(c, 0x0031F4B0, 0x00339CF4);  // 00339CEF call 0x0031F4B0
    c.edi = Pop(c);  // 00339CF4 pop edi
    c.esi = Pop(c);  // 00339CF5 pop esi
    return Ret(c);  // 00339CF6 ret
}

// ProfileMenu_ShowDeleteSuccessDialog (00339FA0)
// ProfileMenu_ShowDeleteSuccessDialog: the profile screen (screen 0xf of the front end, 0x95f8f8 +4) told the
// delete went through (+0x39), then "delete succeeded"
void ProfileMenu_ShowDeleteSuccessDialog(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x95F8F8u);  // 00339FA0 mov eax, [0x0095F8F8]
    c.ecx = R32(c.eax + 0x4u);  // 00339FA5 mov ecx, [eax+0x04]
    c.edx = R32(c.ecx + 0x3Cu);  // 00339FA8 mov edx, [ecx+0x3C]
    Push(c, c.esi);  // 00339FAB push esi
    Push(c, c.edi);  // 00339FAC push edi
    Push(c, 0x1u);  // 00339FAD push 0x01
    Push(c, 0x82DFEBu);  // 00339FAF push 0x82DFEB
    Push(c, 0x0u);  // 00339FB4 push 0x00
    W8(c.edx + 0x39u, uint8_t(0x1u));  // 00339FB6 mov byte ptr [edx+0x39], 0x01
    c.eax = R32(0x95F900u);  // 00339FBA mov eax, [0x0095F900]
    Push(c, 0x0u);  // 00339FBF push 0x00
    Push(c, c.eax);  // 00339FC1 push eax
    c.eax = 0x82AFACu;  // 00339FC2 mov eax, 0x82AFAC
    CallAt(c, 0x003319E0, 0x00339FCC);  // 00339FC7 call 0x003319E0
    c.eax = R32(0x95F900u);  // 00339FCC mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 00339FD1 mov edx, [eax+0x0C]
    c.ecx = 0u;  // 00339FD4 xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 00339FD8 mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00339FDB setnz cl
    Push(c, 0x82B0B0u);  // 00339FDE push 0x82B0B0
    c.esi = R32(c.edx + c.ecx * 4);  // 00339FE3 mov esi, [edx+ecx*4]
    c.eax = R32(c.esi + 0x34u);  // 00339FE6 mov eax, [esi+0x34]
    c.ecx = R32(c.esi + 0x4u);  // 00339FE9 mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + c.eax * 4);  // 00339FEC mov ecx, [ecx+eax*4]
    c.edx = R32(c.ecx);  // 00339FEF mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x30u), 0x00339FF4);  // 00339FF1 call [edx+0x30]
    c.eax = R32(c.esi + 0x34u);  // 00339FF4 mov eax, [esi+0x34]
    W32(c.esi + c.eax * 4 + 0x38u, 0x339F20u);  // 00339FF7 mov dword ptr [esi+eax*4+0x38], 0x339F20
    c.ecx = R32(c.esi + 0x34u);  // 00339FFF mov ecx, [esi+0x34]
    c.edx = R32(c.esi + 0x4u);  // 0033A002 mov edx, [esi+0x04]
    c.ecx = R32(c.edx + c.ecx * 4);  // 0033A005 mov ecx, [edx+ecx*4]
    c.eax = R32(c.ecx);  // 0033A008 mov eax, [ecx]
    Push(c, 0x0u);  // 0033A00A push 0x00
    CallAt(c, R32(c.eax + 0x20u), 0x0033A00F);  // 0033A00C call [eax+0x20]
    W32(c.esi + 0x34u, R32(c.esi + 0x34u) + 1u);  // 0033A00F inc [esi+0x34]
    c.eax = R32(0x95F900u);  // 0033A012 mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 0033A017 mov edx, [eax+0x0C]
    c.ecx = 0u;  // 0033A01A xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 0033A01E mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0033A021 setnz cl
    SetLow8(c.eax, 0x1u);  // 0033A024 mov al, 0x01
    c.edi = R32(c.edx + c.ecx * 4);  // 0033A026 mov edi, [edx+ecx*4]
    CallAt(c, 0x0031F4B0, 0x0033A02E);  // 0033A029 call 0x0031F4B0
    c.edi = Pop(c);  // 0033A02E pop edi
    c.esi = Pop(c);  // 0033A02F pop esi
    return Ret(c);  // 0033A030 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00337F00) { decomp::exact::AutosaveMenu_SelectSlot(ctx); }
DECOMP_FUNC(00338040) { decomp::exact::AutosaveMenu_Update(ctx); }
DECOMP_FUNC(00338100) { decomp::exact::AutosaveMenu_ShowFormatSuccessDialog(ctx); }
DECOMP_FUNC(003381C0) { decomp::exact::AutosaveMenu_OnProfilesRead(ctx); }
DECOMP_FUNC(003388F0) { decomp::exact::ProfileMenu_ShowFormatSuccessDialog(ctx); }
DECOMP_FUNC(00338B70) { decomp::exact::CreateProfileMenu_Finish(ctx); }
DECOMP_FUNC(00338C40) { decomp::exact::CreateProfileMenu_HandleSelect(ctx); }
DECOMP_FUNC(00339C70) { decomp::exact::AutosaveMenu_ShowDeleteSuccessDialog(ctx); }
DECOMP_FUNC(00339FA0) { decomp::exact::ProfileMenu_ShowDeleteSuccessDialog(ctx); }
